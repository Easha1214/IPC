#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <mqueue.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>

#define MAX_MSG 10
#define MSG_SIZE 512

char buffer[MSG_SIZE];

int main(int argc, char **argv)
{
    struct mq_attr attr;
    attr.mq_curmsgs = 0;
    attr.mq_flags = 0;
    attr.mq_maxmsg = MAX_MSG;
    attr.mq_msgsize = MSG_SIZE;

    //opening the message queue with only read permissions,
    //one the sending side, the queue will have write permissions.
    int mq_fd = mq_open("/my_queue", O_RDONLY | O_CREAT, 0660, &attr);

    if(mq_fd == -1)
    {
        perror("Failure in opening\n");
        exit(EXIT_FAILURE);
    }

    while(1)
    {
        memset(buffer, 0, MSG_SIZE);

        //receive the message
        if(mq_receive(mq_fd, buffer, MSG_SIZE, NULL) == -1)
        {
            perror("Failure in receiving\n");
            exit(EXIT_FAILURE);
        }

        printf("Received message:%s\n", buffer);
    }
}