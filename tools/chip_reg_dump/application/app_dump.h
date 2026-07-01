#ifndef _APP_DUMP_H_
#define _APP_DUMP_H_

#define APP_DUMP_DEVNAME				"/dev/chipdump"

void app_dump_rd_byte(unsigned int addr);
void app_dump_rd_length(unsigned int addr, unsigned int length);

#endif

