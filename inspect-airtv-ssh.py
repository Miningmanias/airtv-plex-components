"""Use the known device password for two normal SSH account checks, privately."""
from pathlib import Path
import json
import logging
import paramiko

logging.getLogger('paramiko').setLevel(logging.CRITICAL)
credentials = json.loads(Path('airtv-plex-bridge/.local/credentials.json').read_text())
for user in ('root', credentials['username']):
    client = paramiko.SSHClient()
    client.load_host_keys('airtv-known-hosts')
    try:
        client.connect('192.168.10.58', username=user, password=credentials['password'],
            allow_agent=False, look_for_keys=False, timeout=5, banner_timeout=5,
            auth_timeout=5, disabled_algorithms={'pubkeys': ['rsa-sha2-256','rsa-sha2-512']})
        _, output, _ = client.exec_command('id', timeout=5)
        print('Authenticated SSH account:',user,output.read(512).decode(errors='replace').strip())
        break
    except (paramiko.SSHException, OSError) as error:
        print('Known device credential SSH check:',user,type(error).__name__)
    finally:
        client.close()
