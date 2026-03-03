#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

int main(int argc, char* argv[]){
  int buff_size = 256;
  struct sockaddr_in address, rec;
  int socket_fd;
  int port;
  int len = sizeof(rec);
  char* message = malloc(buff_size);
  // char message[buff_size];
  char rec_buff[buff_size];

  if (argc == 3)
    port = atoi(argv[2]);
  else{
    puts("Specify the ip address and port number!");
    puts("mhttp <address> <port_num>");
    return -1;
  }
  
  socket_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (socket_fd < 0){
    perror("Failed to create socket: ");
    return -1;
  } else{
    puts("Created new socket!");
  }

  address.sin_family = AF_INET;
  address.sin_addr.s_addr = inet_addr(argv[1]);
  address.sin_port = htons(port);

  if (connect(socket_fd, (struct sockaddr*)&address, sizeof(address)) != 0){
    puts("connection failed!");
    perror("Connect()");
    return -1;
  } else {
    puts("Connected to server!");
  }

  printf("Message: ");
  getline(&message, &buff_size, stdin);
  read(socket_fd, rec_buff, buff_size);
  puts(rec_buff);
  int message_len = strlen(message);
  write(socket_fd, &message_len, sizeof(message_len));
  write(socket_fd, message, message_len);
  puts("Done .... Bye!");
  close(socket_fd);
  return 0;
}
