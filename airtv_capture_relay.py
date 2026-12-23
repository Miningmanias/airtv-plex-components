"""Temporary AirTV discovery/TCP relay for the PC's private mobile hotspot.

Forwards native traffic unchanged. Records only the first 256 KiB per direction
for local protocol analysis. No credential values are logged.
"""
import argparse
import asyncio
import ipaddress
import json
import socket
import time
from pathlib import Path


class Discovery(asyncio.DatagramProtocol):
    def __init__(self, device, allowed_network):
        self.device = device
        self.allowed_network = ipaddress.ip_network(allowed_network)
        self.tasks = set()

    def connection_made(self, transport):
        self.transport = transport

    def datagram_received(self, data, peer):
        if ipaddress.ip_address(peer[0]) not in self.allowed_network:
            return
        if len(data) != 32 or data[:6] != bytes.fromhex('010100000200'):
            return
        task = asyncio.create_task(self.reply(data, peer))
        self.tasks.add(task)
        task.add_done_callback(self.tasks.discard)

    async def reply(self, data, peer):
        loop = asyncio.get_running_loop()
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as upstream:
            upstream.setblocking(False)
            await loop.sock_sendto(upstream, data, (self.device, 5004))
            try:
                response, source = await asyncio.wait_for(loop.sock_recvfrom(upstream, 1024), 2)
            except asyncio.TimeoutError:
                return
            if source[0] == self.device and len(response) == 124:
                self.transport.sendto(response, peer)
                print(f'Discovery forwarded to hotspot client {peer[0]}', flush=True)


class Relay:
    def __init__(self, device, output, record_limit=262144, device_port=5401):
        self.device = device
        self.output = output
        self.record_limit = record_limit
        self.device_port = device_port
        self.connections = []
        self.tasks = set()

    def save_summary(self):
        temp = self.output / 'connections.tmp'
        temp.write_text(json.dumps(self.connections, indent=2), encoding='utf8')
        temp.replace(self.output / 'connections.json')

    async def handle(self, reader, writer):
        task = asyncio.current_task()
        self.tasks.add(task)
        index = len(self.connections) + 1
        row = {'id': index, 'client': writer.get_extra_info('peername')[0],
               'started': time.time(), 'closed': False, 'directions': {}}
        self.connections.append(row)
        self.save_summary()
        upstream_writer = None
        try:
            upstream_reader, upstream_writer = await asyncio.wait_for(
                asyncio.open_connection(self.device, self.device_port), 5)

            async def pipe(source, destination, direction):
                path = self.output / f'connection-{index:04d}-{direction}.bin'
                total = recorded = 0
                try:
                    with path.open('xb') as evidence:
                        while chunk := await source.read(65536):
                            if recorded < self.record_limit:
                                piece = chunk[:self.record_limit - recorded]
                                evidence.write(piece)
                                evidence.flush()
                                recorded += len(piece)
                            total += len(chunk)
                            destination.write(chunk)
                            await destination.drain()
                        if destination.can_write_eof():
                            destination.write_eof()
                            await destination.drain()
                finally:
                    row['directions'][direction] = {'bytes': total, 'recorded': recorded,
                                                    'truncated': total > recorded, 'file': path.name}
                    self.save_summary()

            transfers = [asyncio.create_task(pipe(reader, upstream_writer, 'to-airtv')),
                         asyncio.create_task(pipe(upstream_reader, writer, 'from-airtv'))]
            try:
                await asyncio.gather(*transfers)
            finally:
                for transfer in transfers:
                    transfer.cancel()
                await asyncio.gather(*transfers, return_exceptions=True)
        except (OSError, asyncio.TimeoutError) as error:
            row['error_type'] = type(error).__name__
        finally:
            writer.close()
            if upstream_writer:
                upstream_writer.close()
            row['closed'] = True
            self.save_summary()
            self.tasks.discard(task)


async def main(args):
    output = Path(args.output)
    output.mkdir(parents=True, exist_ok=True)
    if (output / 'ready.json').exists():
        raise RuntimeError('Use a new evidence directory for each relay run.')
    relay = Relay(args.device, output)
    discovery = Discovery(args.device, args.allowed_network)
    loop = asyncio.get_running_loop()
    transport, _ = await loop.create_datagram_endpoint(lambda: discovery,
                                                       local_addr=('0.0.0.0', 5004),
                                                       allow_broadcast=True)
    try:
        server = await asyncio.start_server(relay.handle, args.listen, 5401)
        (output / 'ready.json').write_text(json.dumps({'device': args.device, 'listen': args.listen,
            'port': 5401, 'started': time.time(), 'expires_in_seconds': args.seconds}), encoding='utf8')
        print(f'AirTV relay ready on {args.listen}:5401 for {args.seconds} seconds', flush=True)
        try:
            async with server:
                deadline = time.monotonic() + args.seconds
                while time.monotonic() < deadline and not (output / 'stop.flag').exists():
                    await asyncio.sleep(1)
        finally:
            for task in list(relay.tasks) + list(discovery.tasks):
                task.cancel()
            await asyncio.gather(*list(relay.tasks), *list(discovery.tasks), return_exceptions=True)
            (output / 'stopped.json').write_text(json.dumps({'stopped': time.time()}), encoding='utf8')
    finally:
        transport.close()


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--device', required=True)
    parser.add_argument('--listen', required=True)
    parser.add_argument('--allowed-network', default='192.168.137.0/24')
    parser.add_argument('--output', required=True)
    parser.add_argument('--seconds', type=int, default=1200)
    asyncio.run(main(parser.parse_args()))
