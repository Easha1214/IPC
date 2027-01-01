#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <mqueue.h>
#include <errno.h>

#define BUFF_SIZE 512

int main(int argc, char **argv)
{
    char buffer[BUFF_SIZE];

    memset(buffer, 0, BUFF_SIZE);
    printf("Enter the message to send: \n");
    scanf("%s", buffer);
    
    //create a msg queue
    //the last argument denotes the attributes which usualy is dealt by the process that creates the queue.
    //In this scenario, the receiver would create the queue, so that will be executed first.
    int mq_fd = mq_open("/my_queue", O_WRONLY | O_CREAT, 0, 0);

    if(mq_fd == -1)
    {
        perror("mq_open");
        exit(EXIT_FAILURE);
    }

    //send the message
    //So here we specify the queue fd, buffer to be sent, length 
    //and most importantly the priority of the message.
    int mq_send_status = mq_send(mq_fd, buffer, strlen(buffer)+1, 0);

    if(mq_send_status == -1)
    {
        perror("mq_send failure");
        exit(EXIT_FAILURE);
    }

    printf("Message sent\n");
    
    //after sending we are closing the fd, on closing it does not delete the queue
    //which can further be re-opened.
    mq_close(mq_fd);
    return 0;
}