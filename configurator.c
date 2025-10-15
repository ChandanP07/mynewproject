#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <stdlib.h>

#define DRIVER_NAME "/dev/chandan"
#define SET_SIZE_OF_QUEUE _IOW('a','a',int *)
  
int main(void) {
  //open device file
    int fd =open(DRIVER_NAME,O_RDWR);                 // O_RDWR means open for both read,write
    if (fd<0){
        perror("Failed to open the device");
        return -1;
    }
    int size =100;        
    //set queue size
    int retcode=ioctl(fd,SET_SIZE_OF_QUEUE,&size);
    
    //here it checks ioctl call was a success or not
    if (retcode < 0){
        perror("IOCTL SET_SIZE_OF_QUEUE has failed");
        close(fd);
        return -1;
    }
    printf("Queue size is set to%d successfully\n",size);               //if everthing worked then print success
    close(fd);      //close device
    return 0;
}
