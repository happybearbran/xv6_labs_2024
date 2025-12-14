#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

int
main(int argc, char *argv[])
{
  int fd;
  struct stat st;
  int no_follow = 0;  // -L 标志：不跟随符号链接
  int start = 1;

  if(argc < 2){
    fprintf(2, "Usage: stat [-L] file...\n");
    exit(1);
  }

  // 解析 -L 选项
  if(argc >= 2 && strcmp(argv[1], "-L") == 0){
    no_follow = 1;
    start = 2;
  }

  if(start >= argc){
    fprintf(2, "Usage: stat [-L] file...\n");
    exit(1);
  }

  for(int i = start; i < argc; i++){
    // 根据是否有 -L 选项决定是否跟随符号链接
    if(no_follow){
      fd = open(argv[i], O_NOFOLLOW);
    } else {
      fd = open(argv[i], 0);
    }
    
    if(fd < 0){
      fprintf(2, "stat: cannot open %s\n", argv[i]);
      continue;
    }
    if(fstat(fd, &st) < 0){
      fprintf(2, "stat: cannot stat %s\n", argv[i]);
      close(fd);
      continue;
    }
    printf("File: %s\n", argv[i]);
    printf("  Type: %d\n", st.type);
    printf("  Dev: %d\n", st.dev);
    printf("  Ino: %d\n", st.ino);
    printf("  Nlink: %d\n", st.nlink);
    printf("  Size: %d\n", (int)st.size);
    close(fd);
  }
  exit(0);
}
