import chalk from 'chalk';
import {
  getAllConfig,
  getConfig,
  setConfig,
  resetConfig,
  getConfigPath,
} from '../lib/config-store.js';

export function registerConfigCommands(program) {
  const configCmd = program
    .command('config')
    .description('설정을 관리합니다');

  configCmd
    .command('list')
    .description('모든 설정 값을 표시합니다')
    .action(() => {
      const config = getAllConfig();
      console.log(chalk.bold('현재 설정:'));
      for (const [key, value] of Object.entries(config)) {
        const display = value === null ? chalk.gray('(없음)') : value;
        console.log(`  ${chalk.cyan(key)}: ${display}`);
      }
    });

  configCmd
    .command('get <key>')
    .description('설정 값을 조회합니다')
    .action((key) => {
      const value = getConfig(key);
      if (value === undefined) {
        console.error(chalk.red(`✗ 알 수 없는 설정 키: ${key}`));
        process.exit(1);
      }
      console.log(value === null ? chalk.gray('(없음)') : value);
    });

  configCmd
    .command('set <key> <value>')
    .description('설정 값을 변경합니다')
    .action((key, value) => {
      setConfig(key, value);
      console.log(chalk.green(`✓ ${key} = ${value}`));
    });

  configCmd
    .command('reset')
    .description('설정을 초기값으로 되돌립니다')
    .action(() => {
      const defaults = resetConfig();
      console.log(chalk.green('✓ 설정이 초기화되었습니다.'));
      for (const [key, value] of Object.entries(defaults)) {
        const display = value === null ? chalk.gray('(없음)') : value;
        console.log(`  ${chalk.cyan(key)}: ${display}`);
      }
    });

  configCmd
    .command('path')
    .description('설정 파일 경로를 표시합니다')
    .action(() => {
      console.log(getConfigPath());
    });
}
