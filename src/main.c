#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

void recieve_resp(int sock_fd){
  const int buff_size = 2;
  char rec_buff[buff_size+1];
  rec_buff[buff_size] = '\0';
  int resp_len;

  read(sock_fd, &resp_len, sizeof(resp_len));
  printf("message size: %d\n[client] ", resp_len);
  for (int i = 0; i < resp_len/buff_size; i++){
    read(sock_fd, rec_buff, buff_size);
    printf("%s", rec_buff);
  }
  if (resp_len % buff_size){
    memset(rec_buff, 0, buff_size);
    read(sock_fd, rec_buff, buff_size);
    printf("%s", rec_buff);
  }
}


int main(int argc, char* argv[]){
  const int buff_size = 5;
  struct sockaddr_in address, rec;
  int socket_fd;
  int port;
  int len = sizeof(rec);
  char message[] = "hello\n";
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
  
  if (bind(socket_fd, (struct sockaddr *)&address, sizeof(address)) != 0){
    puts("Binding failed!");
    perror("bind()");
    return -1;
  } else{
    puts("Binding successful!");
  }

  if (listen(socket_fd, 0) != 0){
    puts("Error listening!");
    perror("listen()");
    return -1;
  } else{
    puts("Listening....");
  }

  int new_socket = accept(socket_fd, (struct sockaddr *)&rec, &len);
  if (new_socket < 0){
    puts("server connection failed!");
    perror("accept()");
    return -1;
  } else{
    puts("Hello! we are connected!");
  }

  write(new_socket, message, strlen(message));
  recieve_resp(new_socket);

  close(socket_fd);
  return 0;
}
