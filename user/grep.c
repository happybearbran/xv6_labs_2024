// Simple grep.  Only supports ^ . * $ operators.
// Added -i option for case-insensitive matching
#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

char buf[1024];
int ignore_case = 0;  // -i 标志

int match(char*, char*);

// 转换为小写
char my_tolower(char c)
{
    if(c >= 'A' && c <= 'Z')
        return c + ('a' - 'A');
    return c;
}

// 比较两个字符（考虑大小写）
int charcmp(char a, char b)
{
    if(ignore_case)
        return my_tolower(a) == my_tolower(b);
    return a == b;
}

void
grep(char *pattern, int fd)
{
  int n, m;
  char *p, *q;

  m = 0;
  while((n = read(fd, buf+m, sizeof(buf)-m-1)) > 0){
    m += n;
    buf[m] = '\0';
    p = buf;
    while((q = strchr(p, '\n')) != 0){
      *q = 0;
      if(match(pattern, p)){
        *q = '\n';
        write(1, p, q+1 - p);
      }
      p = q+1;
    }
    if(m > 0){
      m -= p - buf;
      memmove(buf, p, m);
    }
  }
}

int
main(int argc, char *argv[])
{
  int fd, i;
  char *pattern;
  int file_start = 2;

  if(argc <= 1){
    fprintf(2, "usage: grep [-i] pattern [file ...]\n");
    exit(1);
  }

  // 检查 -i 选项
  if(strcmp(argv[1], "-i") == 0){
    ignore_case = 1;
    if(argc <= 2){
      fprintf(2, "usage: grep [-i] pattern [file ...]\n");
      exit(1);
    }
    pattern = argv[2];
    file_start = 3;
  } else {
    pattern = argv[1];
    file_start = 2;
  }

  if(argc <= file_start){
    grep(pattern, 0);
    exit(0);
  }

  for(i = file_start; i < argc; i++){
    if((fd = open(argv[i], O_RDONLY)) < 0){
      printf("grep: cannot open %s\n", argv[i]);
      exit(1);
    }
    grep(pattern, fd);
    close(fd);
  }
  exit(0);
}

// Regexp matcher from Kernighan & Pike,
// The Practice of Programming, Chapter 9, or
// https://www.cs.princeton.edu/courses/archive/spr09/cos333/beautiful.html

int matchhere(char*, char*);
int matchstar(int, char*, char*);

int
match(char *re, char *text)
{
  if(re[0] == '^')
    return matchhere(re+1, text);
  do{  // must look at empty string
    if(matchhere(re, text))
      return 1;
  }while(*text++ != '\0');
  return 0;
}

// matchhere: search for re at beginning of text
int matchhere(char *re, char *text)
{
  if(re[0] == '\0')
    return 1;
  if(re[1] == '*')
    return matchstar(re[0], re+2, text);
  if(re[0] == '$' && re[1] == '\0')
    return *text == '\0';
  if(*text!='\0' && (re[0]=='.' || charcmp(re[0], *text)))
    return matchhere(re+1, text+1);
  return 0;
}

// matchstar: search for c*re at beginning of text
int matchstar(int c, char *re, char *text)
{
  do{  // a * matches zero or more instances
    if(matchhere(re, text))
      return 1;
  }while(*text!='\0' && (charcmp(*text++, c) || c=='.'));
  return 0;
}
