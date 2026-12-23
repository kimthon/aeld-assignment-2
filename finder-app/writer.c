#include<unistd.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<syslog.h>

#include<string.h>
#include<stdio.h>

int main(int argc, char* argv[])
{
    int fd;
    char *filedir;
    char *writefile;

    openlog(NULL, 0, LOG_USER);

    // 1. Argument Check
    if(argc < 3) {
        fprintf(stderr, "Usage: %s <file_path> <string>\n", argv[0]);
        return 1;
    }

    filedir   = argv[1];
    writefile = argv[2];

    // 2. Create File
    if((fd =  open(filedir, O_WRONLY | O_CREAT | O_TRUNC, 0644)) < 0) {
        syslog(LOG_ERR, "open failed (%s): %m", filedir);
        closelog();
        return 1;
    }

    if(write(fd, writefile, strlen(writefile)) < 0) {
        syslog(LOG_ERR, "write(%s) failed: %m", filedir);
        close(fd);
        closelog();
        return 1;
    }

    // 3. loging result
    syslog(LOG_USER, "Writing %s to %s", writefile, filedir);

    // 4. Close FD
    close(fd);
    closelog();

    return 0;
}
