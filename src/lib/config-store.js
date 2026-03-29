import fs from 'node:fs';
import path from 'node:path';
import os from 'node:os';

const CONFIG_DIR = path.join(os.homedir(), '.miraeboy-cli');
const CONFIG_FILE = path.join(CONFIG_DIR, 'config.json');

const DEFAULTS = {
  host: 'localhost',
  port: 8080,
  token: null,
  autoReconnect: true,
  timeout: 5000,
};

function ensureConfigDir() {
  if (!fs.existsSync(CONFIG_DIR)) {
    fs.mkdirSync(CONFIG_DIR, { recursive: true });
  }
}

function readConfig() {
  ensureConfigDir();
  if (!fs.existsSync(CONFIG_FILE)) {
    return { ...DEFAULTS };
  }
  try {
    const data = fs.readFileSync(CONFIG_FILE, 'utf-8');
    return { ...DEFAULTS, ...JSON.parse(data) };
  } catch {
    return { ...DEFAULTS };
  }
}

function writeConfig(config) {
  ensureConfigDir();
  fs.writeFileSync(CONFIG_FILE, JSON.stringify(config, null, 2) + '\n', {
    mode: 0o600,
  });
}

export function getConfig(key) {
  const config = readConfig();
  return key ? config[key] : config;
}

export function getAllConfig() {
  return readConfig();
}

export function setConfig(key, value) {
  const config = readConfig();
  // Auto-convert numeric values
  if (key === 'port' || key === 'timeout') {
    value = Number(value);
  }
  // Auto-convert boolean values
  if (key === 'autoReconnect') {
    value = value === 'true' || value === true;
  }
  config[key] = value;
  writeConfig(config);
  return config;
}

export function resetConfig() {
  writeConfig({ ...DEFAULTS });
  return { ...DEFAULTS };
}

export function getConfigPath() {
  return CONFIG_FILE;
}
