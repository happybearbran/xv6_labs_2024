#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

char *target_name = 0;
int target_type = -1;

char*
basename(char *path)
{
  char *p = path + strlen(path);
  while(p >= path && *p != '/')
    p--;
  return p + 1;
}

void
find(char *path)
{
  char buf[512], *p;
  int fd;
  struct dirent de;
  struct stat st;

  if((fd = open(path, 0)) < 0){
    fprintf(2, "find: cannot open %s\n", path);
    return;
  }

  if(fstat(fd, &st) < 0){
    fprintf(2, "find: cannot stat %s\n", path);
    close(fd);
    return;
  }

  char *name = basename(path);

  int name_match = (target_name == 0 || strcmp(name, target_name) == 0);
  int type_match = (target_type == -1 || st.type == target_type);

  switch(st.type){
  case T_FILE:
  case T_SYMLINK:
    if(name_match && type_match){
      printf("%s\n", path);
    }
    break;

  case T_DIR:
    if(name_match && type_match){
      printf("%s\n", path);
    }

    if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
      fprintf(2, "find: path too long\n");
      break;
    }
    strcpy(buf, path);
    p = buf + strlen(buf);
    *p++ = '/';
    while(read(fd, &de, sizeof(de)) == sizeof(de)){
      if(de.inum == 0)
        continue;
      if(strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
        continue;
      memmove(p, de.name, DIRSIZ);
      p[DIRSIZ] = 0;
      find(buf);
    }
    break;
  }
  close(fd);
}

int
main(int argc, char *argv[])
{
  char *path = ".";
  int i;

  if(argc < 2){
    find(path);
    exit(0);
  }

  i = 1;
  if(argv[1][0] != '-'){
    path = argv[1];
    i = 2;
  }

  while(i < argc){
    if(strcmp(argv[i], "-name") == 0){
      if(i + 1 >= argc){
        fprintf(2, "find: -name requires an argument\n");
        exit(1);
      }
      target_name = argv[i + 1];
      i += 2;
    } else if(strcmp(argv[i], "-type") == 0){
      if(i + 1 >= argc){
        fprintf(2, "find: -type requires an argument\n");
        exit(1);
      }
      if(strcmp(argv[i + 1], "f") == 0){
        target_type = T_FILE;
      } else if(strcmp(argv[i + 1], "d") == 0){
        target_type = T_DIR;
      } else if(strcmp(argv[i + 1], "l") == 0){
        target_type = T_SYMLINK;
      } else {
        fprintf(2, "find: unknown type %s\n", argv[i + 1]);
        exit(1);
      }
      i += 2;
    } else {
      if(target_name == 0){
        target_name = argv[i];
      }
      i++;
    }
  }

  find(path);
  exit(0);
}
