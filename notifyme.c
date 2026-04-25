/* notifyme.c */

#include <stdio.h>
#include <sys/inotify.h>



int main(int argc, char *argv[])
{
    if(argc != 2){
        printf("Usage: %s <watch-directory>\n", argv[0]);
        return -1;
    }
    printf("watching directory %s \n",argv[1]);

    return 0;
}