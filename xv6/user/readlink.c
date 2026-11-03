#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "kernel/param.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
    int fd, n;
    struct stat st;
    char buf[MAXPATH];

    if (argc!=2) {
        fprintf(2, "Usage: readlink path\n");
        exit(1);
    }
    // O_NOFOLLOW so we get the link itself and not the file it points to
    if ((fd=open(argv[1], O_RDONLY | O_NOFOLLOW))<0) {
        fprintf(2, "readlink: cannot open %s\n", argv[1]);
        exit(1);
    }
    if (fstat(fd, &st)<0 || st.type!=T_SYMLINK) {
        fprintf(2, "readlink: %s is not a symlink\n", argv[1]);
        exit(1);
    }
    if ((n=read(fd, buf, sizeof(buf)-1))<=0) {
        fprintf(2, "readlink: cannot read %s\n", argv[1]);
        exit(1);
    }
    buf[n]=0; // read doesn't add the \0
    printf("%s\n", buf);
    close(fd);
    exit(0);
}
