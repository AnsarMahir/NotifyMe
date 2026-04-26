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

    char *watch_dir = argv[1];

    int fd = inotify_init();
    if(fd<0){
        perror("inotify_init");
        fclose(fd);
        return -1;
    }

     inotify_add_watch(fd,argv[1],IN_CLOSE_WRITE|IN_DELETE);

     if(fd<0){
        perror("inotify_init");
        fclose(fd);
        return -1;
    }

    char buffer[4096];

    while(1){ // if you use true, add the header file #include <stdbool.h>

        ssize_t len = read(fd, buffer, sizeof(buffer)); // read is a blocking call, it will wait until an event occurs
        if(len<0){
            perror("could not read from file");
            fclose(fd);
            return -1;
        }
        printf("Detected something \n");
        for (size_t i = 0; i < len; ) {

        struct inotify_event *event = (struct inotify_event *)&buffer[i];
        printf("%s: %s\n", (IN_CLOSE_WRITE & event->mask) == 0 ? "Deleted" : "Created",event->name);
        i += sizeof(struct inotify_event) + event->len;
        }
    }

    return 0;
}