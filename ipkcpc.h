/******************************************************************************************************************/
/*                                                                                                                */
/* Project: IPK-project1                                                                                          */
/* Project description: TCP and UDP client used for server communication through PK Calculator Protocol (IPKCP).  */
/* Part: Client header.                                                                                           */
/* Author: Pavel Balusek (xbalus03)                                                                               */
/* Last change date: 21.03.2023                                                                                   */
/*                                                                                                                */
/******************************************************************************************************************/

#define _POSIX_C_SOURCE 200809L

#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <getopt.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <signal.h>

#include "error.h"

#define BUFSIZE 512
#define CHAR_SIZE sizeof(char)
#define TCP_DISCONNECT_COMMAND "BYE\n"

typedef enum __socket_type SocketType;

typedef enum
{
    UNDEF_MODE,
    UDP_MODE,
    TCP_MODE
} NetMode;

// FUNCTIONS

/**
 * @brief Receive TCP response from a server and print it to stdout.
 * 
 */
void receiveTCP();

/**
 * @brief Send client message to a TCP server host.
 * 
 * @param buf Buffered client message.
 * @param size Byte size of the message.
 */
void sendTCP(char *buf, int size);

/**
 * @brief Clear program memory before exit.
 * 
 */
void clearMemory();

/**
 * @brief Exit program with status code and clear program memory.
 * 
 */
void endProgram();

/**
 * @brief Function to handle interrupt signal.
 * 
 * @param sig Signal.
 */
void interruptHandler(int sig);

/**
 * @brief Function for parsing program arguments to global variables.
 *
 * @param argc Argument count.
 * @param argv Array of arguments.
 */
void parseArgs(int argc, char **argv);

/**
 * @brief Initialize socket based on selected program mode.
 *
 * @param socketType Type of socket. (TCP, UDP)
 */
void initSocket(SocketType socketType);

/**
 * @brief Establish TCP connection with given address and send all command data from stdin.
 *
 */
void connectTCP();

/**
 * @brief Send all command data to UDP address as IPK Calculator Protocol (IPKCP).
 *
 */
void connectUDP();

/**
 * @brief Starting function of the client.
 *
 * @param argc Argument count.
 * @param argv Array of arguments.
 * @return Program status.
 */
int main(int argc, char *argv[]);