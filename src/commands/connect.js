import chalk from 'chalk';
import { getAllConfig } from '../lib/config-store.js';
import * as conn from '../lib/connection.js';

export function registerConnectCommands(program) {
  program
    .command('connect')
    .description('서버에 연결합니다')
    .option('-H, --host <host>', '서버 호스트 주소')
    .option('-p, --port <port>', '서버 포트', parseInt)
    .action(async (opts) => {
      try {
        const config = { ...getAllConfig(), ...stripUndefined(opts) };
        console.log(chalk.yellow(`연결 중... ${config.host}:${config.port}`));
        const ws = await conn.connect(config);
        console.log(chalk.green(`✓ 서버 연결 성공: ${config.host}:${config.port}`));
        console.log(chalk.gray(`  상태: ${conn.getStatus(ws)}`));
        await conn.disconnect(ws);
      } catch (err) {
        console.error(chalk.red(`✗ ${err.message}`));
        process.exit(1);
      }
    });

  program
    .command('disconnect')
    .description('서버 연결을 종료합니다')
    .action(async () => {
      try {
        const config = getAllConfig();
        const ws = await conn.connect(config);
        await conn.disconnect(ws);
        console.log(chalk.green('✓ 서버 연결이 종료되었습니다.'));
      } catch (err) {
        console.error(chalk.red(`✗ ${err.message}`));
        process.exit(1);
      }
    });

  program
    .command('reconnect')
    .description('서버에 재연결합니다')
    .option('-H, --host <host>', '서버 호스트 주소')
    .option('-p, --port <port>', '서버 포트', parseInt)
    .action(async (opts) => {
      try {
        const config = { ...getAllConfig(), ...stripUndefined(opts) };
        console.log(chalk.yellow(`재연결 중... ${config.host}:${config.port}`));
        const ws = await conn.reconnect(config);
        console.log(chalk.green(`✓ 서버 재연결 성공: ${config.host}:${config.port}`));
        console.log(chalk.gray(`  상태: ${conn.getStatus(ws)}`));
        await conn.disconnect(ws);
      } catch (err) {
        console.error(chalk.red(`✗ ${err.message}`));
        process.exit(1);
      }
    });
}

function stripUndefined(obj) {
  return Object.fromEntries(
    Object.entries(obj).filter(([, v]) => v !== undefined)
  );
}
