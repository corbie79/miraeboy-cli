import WebSocket from 'ws';

const STATUS_MAP = {
  [WebSocket.CONNECTING]: 'CONNECTING',
  [WebSocket.OPEN]: 'OPEN',
  [WebSocket.CLOSING]: 'CLOSING',
  [WebSocket.CLOSED]: 'CLOSED',
};

export function getStatus(ws) {
  if (!ws) return 'DISCONNECTED';
  return STATUS_MAP[ws.readyState] || 'UNKNOWN';
}

export function connect(config) {
  const { host, port, token, timeout = 5000 } = config;
  const url = `ws://${host}:${port}`;

  return new Promise((resolve, reject) => {
    const ws = new WebSocket(url);

    const timer = setTimeout(() => {
      ws.terminate();
      reject(new Error(`연결 시간 초과 (${timeout}ms): ${url}`));
    }, timeout);

    ws.on('open', () => {
      clearTimeout(timer);
      if (token) {
        ws.send(JSON.stringify({ type: 'auth', token }));
      }
      resolve(ws);
    });

    ws.on('error', (err) => {
      clearTimeout(timer);
      reject(new Error(`연결 실패: ${url} - ${err.message}`));
    });
  });
}

export function disconnect(ws) {
  return new Promise((resolve) => {
    if (!ws || ws.readyState === WebSocket.CLOSED) {
      resolve();
      return;
    }
    ws.on('close', () => resolve());
    ws.close();
    // Force close after 3 seconds
    setTimeout(() => {
      ws.terminate();
      resolve();
    }, 3000);
  });
}

export async function reconnect(config) {
  // disconnect is handled externally if needed
  return connect(config);
}

export function send(ws, payload) {
  return new Promise((resolve, reject) => {
    if (!ws || ws.readyState !== WebSocket.OPEN) {
      reject(new Error('서버에 연결되어 있지 않습니다.'));
      return;
    }

    const timer = setTimeout(() => {
      reject(new Error('응답 시간 초과 (10초)'));
    }, 10000);

    const handler = (data) => {
      clearTimeout(timer);
      try {
        resolve(JSON.parse(data.toString()));
      } catch {
        resolve(data.toString());
      }
    };

    ws.once('message', handler);
    ws.send(JSON.stringify(payload), (err) => {
      if (err) {
        clearTimeout(timer);
        ws.off('message', handler);
        reject(new Error(`전송 실패: ${err.message}`));
      }
    });
  });
}

export function ping(ws) {
  return new Promise((resolve, reject) => {
    if (!ws || ws.readyState !== WebSocket.OPEN) {
      reject(new Error('서버에 연결되어 있지 않습니다.'));
      return;
    }

    const start = Date.now();
    const timer = setTimeout(() => {
      reject(new Error('핑 시간 초과 (5초)'));
    }, 5000);

    ws.once('pong', () => {
      clearTimeout(timer);
      const latency = Date.now() - start;
      resolve({ alive: true, latency });
    });

    ws.ping();
  });
}
