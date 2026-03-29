import chalk from 'chalk';
import { getAllConfig } from '../lib/config-store.js';
import * as conn from '../lib/connection.js';

export function registerStatusCommands(program) {
  program
    .command('status')
    .description('서버 연결 상태를 확인합니다')
    .action(async () => {
      const config = getAllConfig();
      console.log(chalk.bold('서버 정보:'));
      console.log(`  호스트: ${config.host}`);
      console.log(`  포트:   ${config.port}`);
      console.log(`  인증:   ${config.token ? '설정됨' : '없음'}`);
      console.log();

      try {
        const ws = await conn.connect(config);
        const status = conn.getStatus(ws);
        console.log(chalk.green(`  상태: ${status}`));
        await conn.disconnect(ws);
      } catch (err) {
        console.log(chalk.red(`  상태: 연결 불가 - ${err.message}`));
      }
    });

  program
    .command('ping')
    .description('서버에 핑을 보냅니다')
    .option('-c, --count <n>', '핑 횟수', parseInt, 1)
    .action(async (opts) => {
      const config = getAllConfig();
      let ws;

      try {
        ws = await conn.connect(config);
        console.log(chalk.bold(`PING ${config.host}:${config.port}`));

        const latencies = [];
        for (let i = 0; i < opts.count; i++) {
          try {
            const result = await conn.ping(ws);
            latencies.push(result.latency);
            console.log(`  응답: 지연시간=${chalk.green(result.latency + 'ms')}`);
          } catch (err) {
            console.log(`  ${chalk.red('시간 초과')}`);
          }
        }

        if (latencies.length > 0) {
          const avg = (latencies.reduce((a, b) => a + b, 0) / latencies.length).toFixed(1);
          const min = Math.min(...latencies);
          const max = Math.max(...latencies);
          console.log();
          console.log(`--- 통계 ---`);
          console.log(`  ${opts.count}개 전송, ${latencies.length}개 수신, ${((1 - latencies.length / opts.count) * 100).toFixed(0)}% 손실`);
          console.log(`  지연시간 최소/평균/최대 = ${min}/${avg}/${max} ms`);
        }
      } catch (err) {
        console.error(chalk.red(`✗ ${err.message}`));
        process.exit(1);
      } finally {
        if (ws) await conn.disconnect(ws);
      }
    });
}
