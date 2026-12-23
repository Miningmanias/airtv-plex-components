const host = process.env.AIRTV_BIND_HOST || '127.0.0.1';
const port = process.env.AIRTV_HTTP_PORT || '8098';
try {
  const response = await fetch(`http://${host}:${port}/healthz`, { signal: AbortSignal.timeout(4000) });
  const value = await response.json() as { ready?: boolean; channels?: number };
  process.exit(response.ok && value.ready === true && Number(value.channels) > 0 ? 0 : 1);
} catch { process.exit(1); }
export {};
