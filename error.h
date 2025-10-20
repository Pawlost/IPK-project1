/******************************************************************************************************************/
/*                                                                                                                */
/* Project: IPK-project1                                                                                          */
/* Project description: TCP and UDP client used for server communication through PK Calculator Protocol (IPKCP).  */
/* Part: Error handler header.                                                                                    */
/* Author: Pavel Balusek (xbalus03)                                                                               */
/* Last change date: 21.03.2023                                                                                   */
/*                                                                                                                */
/******************************************************************************************************************/

#include <stdlib.h>
#include <stdio.h>

/**
 * @brief Print socket error to stderr and change status code.
 *
 */
void socketError();

/**
 * @brief Print program argument count error to stderr and change status code.
 *
 * @param count Number of arguments.
 */
void argCountError(int count);

/**
 * @brief Print program argument error to stderr and change status code.
 *
 * @param arg Wrong argument.
 */
void argError(char arg);

/**
 * @brief Print host search error to stderr and change status code.
 *
 * @param serverHostname Name of the searched host.
 */
void hostError(char *serverHostname);

/**
 * @brief Print allocation error to stderr and change status code.
 *
 */
void allocError();

/**
 * @brief Print host connection error to stderr and change status code.
 *
 */
void connectError();

/**
 * @brief Print error when sending message to a server.
 *
 */
void sendError();

/**
 * @brief Print error when receiving message from a server.
 *
 */
void receiveError();

/**
 * @brief Get status code of the running program.
 *
 * @return EXIT_SUCCESS during successful execution. EXIT_FAILURE during program failure.
 */
int getStatusCode();