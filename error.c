/******************************************************************************************************************/
/*                                                                                                                */
/* Project: IPK-project1                                                                                          */
/* Project description: TCP and UDP client used for server communication through PK Calculator Protocol (IPKCP).  */
/* Part: Error handler source code.                                                                               */
/* Author: Pavel Balusek (xbalus03)                                                                               */
/* Last change date: 21.03.2023                                                                                   */
/*                                                                                                                */
/******************************************************************************************************************/

#include "error.h"

// Default program status code is success.
int statusCode = EXIT_SUCCESS;

void socketError()
{
    perror("ERROR: socket \n");
    statusCode = EXIT_FAILURE;
}

void argCountError(int count)
{
    fprintf(stderr, "ERROR: Wrong argument count: %d . Usage: ipkcpc -h <host> -p <port> -m <mode> \n", count);
    statusCode = EXIT_FAILURE;
}

void argError(char arg)
{
    fprintf(stderr, "ERROR: Wrong argument: %c . Usage: ipkcpc -h <host> -p <port> -m <mode> \n", arg);
    statusCode = EXIT_FAILURE;
}

void hostError(char *serverHostname)
{
    fprintf(stderr, "ERROR: no such host as %s\n", serverHostname);
    statusCode = EXIT_FAILURE;
}

void allocError()
{
    perror("ERROR: Memory not allocated \n");
    statusCode = EXIT_FAILURE;
}

void connectError()
{
    perror("ERROR: connection error \n");
    statusCode = EXIT_FAILURE;
}

void sendError()
{
    perror("ERROR: error when sending a packet \n");
}

void receiveError()
{
    perror("ERROR: error when receiving a packet \n");
}

int getStatusCode()
{
    return statusCode;
}