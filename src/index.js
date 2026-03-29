import { Command } from 'commander';
import { registerConnectCommands } from './commands/connect.js';
import { registerStatusCommands } from './commands/status.js';
import { registerConfigCommands } from './commands/config.js';
import { registerSendCommands } from './commands/send.js';

export const program = new Command();

program
  .name('miraeboy')
  .description('miraeboy 서버 CLI 연결제어용')
  .version('1.0.0');

registerConnectCommands(program);
registerStatusCommands(program);
registerConfigCommands(program);
registerSendCommands(program);
