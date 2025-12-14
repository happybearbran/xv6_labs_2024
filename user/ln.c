#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int symbolic = 0;
  char *old, *new;

  if(argc < 3){
    fprintf(2, "Usage: ln [-s] old new\n");
    exit(1);
  }

  if(strcmp(argv[1], "-s") == 0){
    symbolic = 1;
    if(argc != 4){
      fprintf(2, "Usage: ln [-s] old new\n");
      exit(1);
    }
    old = argv[2];
    new = argv[3];
  } else {
    if(argc != 3){
      fprintf(2, "Usage: ln [-s] old new\n");
      exit(1);
    }
    old = argv[1];
    new = argv[2];
  }

  if(symbolic){
    if(symlink(old, new) < 0){
      fprintf(2, "ln: symlink %s %s: failed\n", old, new);
      exit(1);
    }
  } else {
    if(link(old, new) < 0){
      fprintf(2, "ln: link %s %s: failed\n", old, new);
      exit(1);
    }
  }
  exit(0);
}
