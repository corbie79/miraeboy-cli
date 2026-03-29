import chalk from 'chalk';
import { getAllConfig } from '../lib/config-store.js';
import * as conn from '../lib/connection.js';

export function registerSendCommands(program) {
  program
    .command('send <command> [args...]')
    .description('서버에 명령을 전송합니다')
    .option('--json <data>', 'JSON 형식으로 직접 전송')
    .action(async (command, args, opts) => {
      const config = getAllConfig();
      let ws;

      try {
        ws = await conn.connect(config);

        let payload;
        if (opts.json) {
          try {
            payload = JSON.parse(opts.json);
          } catch {
            console.error(chalk.red('✗ 잘못된 JSON 형식입니다.'));
            process.exit(1);
          }
        } else {
          payload = { type: 'command', command, args };
        }

        console.log(chalk.yellow(`전송 중: ${JSON.stringify(payload)}`));
        const response = await conn.send(ws, payload);
        console.log(chalk.green('✓ 응답:'));
        if (typeof response === 'object') {
          console.log(JSON.stringify(response, null, 2));
        } else {
          console.log(response);
        }
      } catch (err) {
        console.error(chalk.red(`✗ ${err.message}`));
        process.exit(1);
      } finally {
        if (ws) await conn.disconnect(ws);
      }
    });
}
