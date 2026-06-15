#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/time.h>
#include <linux/input.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>

// 尋找你的鍵盤裝置（通常 event3 或 event4 是鍵盤，視系統而定）
// 你可以透過指令 `cat /proc/bus/input/devices` 來確認
#define KEYBOARD_DEV "/dev/input/event2"
const char *LOG_FILE = "/media/andyhsueh/Storage1/sideproject/Linux_Programming_Interface/daemon_keylogger.txt";
int main(int argc, char* argv[]) {
	int keyboard_fd = open(KEYBOARD_DEV, O_RDONLY);
	if (keyboard_fd == -1) {
		printf("Cannot open keyboard event file descriptor!!\n");
		return -1;
	}
	
	// r for reading, w for writing, a for appending
	FILE *log_fp = fopen(LOG_FILE, "a");
	if (!log_fp) {
		close(keyboard_fd);
		printf("Cannot open log file!!\n");
		return -1;
	}
	
	fprintf(log_fp, "[INFO] Keyboard Monitor Daemon Started.\n");
  fflush(log_fp);
  
  struct input_event ev;
  while (true) {
 		ssize_t n = read(keyboard_fd, &ev, sizeof(struct input_event));
 		if (n < (ssize_t)sizeof(struct input_event)) {
			fprintf(log_fp, "[ERROR] Read error or incomplete event.\n");
      break;
 		}
 		
		// ev.type == EV_KEY 代表這是「按鍵事件」
    // ev.value == 1 代表「按下 (Press)」，0 代表「放開 (Release)」，2 代表「長按 (Repeat)」
    if (ev.type == EV_KEY && ev.value == 0) {
        // ev.code 是核心定義的按鍵編號（例如 30 代表 A 鍵，這定義在 <linux/input-event-codes.h>）
        fprintf(log_fp, "Keycode detected: %d\n", ev.code);
        fflush(log_fp); // 立刻沖刷進硬碟，方便我們即時觀看
    }
 	} 
 	
	close(keyboard_fd);
  fclose(log_fp);
  return 0;
}
