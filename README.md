# IPK-projekt1

Author: Pavel Balusek (xbalus03)

## Table of contents

* [Project description](#project-description)
* [Important code](#important-code)
    * [error file](#error-file)
    * [ipkcpc file](#ipkcpc-file)
* [Tests](#tests)
* [Extra functionality](extra-functionality)
* [Licence](#licence)
* [Sources](#contact)
    * [Bibliographic citations](#bibliographic-citations)
    * [Libraries](#libraries)

## Project description
TCP and UDP client used for server communication through PK Calculator Protocol (IPKCP)

Client for the IPK Calculator Protocol [1] network communication. The client is able to communicate with any server using IPKCP.

The client is started using: `ipkcpc -h <host> -p <port> -m <mode>` where host is the IPv4 address of the server, port the server port, and mode either tcp or udp (e.g., ipkcpc -h 1.2.3.4 -p 2023 -m udp).[2]

The client will use the appropriate protocol variant depending on the selected mode (binary for UDP, textual for TCP). It will read a list of commands from the standard input, one per line, and print the received responses on the standard output. Responses should be formatted according to the examples below. Any (client) errors should be printed to the standard error output.[2]

The client should react to the Interrupt signal (C-c) by gracefully exiting, cleanly terminating the connection as appropriate for the selected mode. [2]

## Important code

The project has these the most important parts.


### error file
This file is used as a supporting file for handling error.

### ipkcpc file

* This file is the main file of a project.
* It contains global variables for sockets and reading from stdin.

* `int main(int argc, char *argv[]);` function:
    * Starting function of the client.
    * Parse arguments, sets interrupt handler, initializes socket and starts connection.

* `void parseArgs(int argc, char **argv)` function:
    * Handles parsing program arguments, gets argument values and saves the values into global variables.
    * Uses `getopt` library.

* `void connectUDP()` function:
    * For each data line sends an IPKCP UDP packet.
    * Creates and parses read data into IPKCP packet.
    * After receiving server response, prints it to stdout.

* `void initSocket(SocketType socketType)` function:
    * Finds host address and initializes TCP or UDP socket.

* `void connectTCP()` function:
    * Initializes TCP connection with host server.
    * Insert each data line into a socket and sends it to a host server.
    * After receiving server response, prints it to stdout.
    * During user interrupt, connection is closed in `clearMemory()` function.

Code for initializing socket.
```c
    // Zeros server address memory
    memset(&serverAddress, 0, sizeof(struct sockaddr_in));

    // set IPv4 family communication
    serverAddress.sin_family = AF_INET;

    // convert host name to address
    serverAddress.sin_addr.s_addr = inet_addr(he->h_name);

    // set address port
    serverAddress.sin_port = htons(portNumber);

    // Create a socket based on global variables.
    if ((clientSocket = socket(AF_INET, socketType, 0)) <= 0)
    {
        // If there was an error during socket initialization, end program.
        socketError();
        endProgram();
    }
```

Code for parsing IPKCP packets.
```c
        // Initialize IPKCP packet.
        int packetSize = (nread + 2) * CHAR_SIZE;
        char packet[packetSize + 1];
        packet[packetSize] = '\0';

        // Zero all bytes in a packet
        memset(packet, 0, packetSize);

        // Add data size to the IPKCP packet.
        memset(packet + CHAR_SIZE, (char)nread, 1);

        // Add data to IPKCP packet.
        memcpy(packet + CHAR_SIZE * 2, line, nread);
```

Code for decoding received IPKCP packets.
```c
        // Decompiles data from response packet.
        int statusCode = buf[1];
        int length = buf[2];
        char message[length + 1];
        message[length] = '\0';
        memcpy(message, buf + (3 * CHAR_SIZE), length);
```

## Tests

Tests for testing this application are run by modifying commands in `./testall.sh` on linux.

** Testing environment **: This project was tested on virtual machine NixOS [3].

This project was tested using basic tests, valgrind and on interrupted tcp connection under specific conditions.

![Test screenshot](./screenshots/testScreen.png)

## Extra functionality
By implementing [getopt.h](https://pubs.opengroup.org/onlinepubs/009696799/functions/getopt.html) arguments should work better then in standard implementation.

## Licence

This project is licensed under the GPLv3 License - see the [LICENSE](LICENSE) file for details.

## Sources

* [Changelog](https://keepachangelog.com/en/1.0.0/)

### Bibliographic citations
[1] [IPK Calculator Protocol](https://git.fit.vutbr.cz/NESFIT/IPK-Projekty/src/branch/master/Project%201/Protocol.md)
[2] [Project description](https://git.fit.vutbr.cz/NESFIT/IPK-Projekty/src/branch/master/Project%201#Task)
[3] [NixOS VM](https://git.fit.vutbr.cz/NESFIT/IPK-Projekty/src/branch/master#Developer-Environment-and-Virtualization-Remarks)

### Libraries
* [stdbool.h](https://pubs.opengroup.org/onlinepubs/009695399/basedefs/stdbool.h.html)
* [stdlib.h](https://pubs.opengroup.org/onlinepubs/009695399/basedefs/stdlib.h.html)
* [stdio.h](https://pubs.opengroup.org/onlinepubs/7908799/xsh/stdio.h.html)
* [unistd.h](https://pubs.opengroup.org/onlinepubs/7908799/xsh/unistd.h.html)
* [string.h](https://pubs.opengroup.org/onlinepubs/7908799/xsh/string.h.html)
* [getopt.h](https://pubs.opengroup.org/onlinepubs/009696799/functions/getopt.html)
* [sys/socket.h](https://pubs.opengroup.org/onlinepubs/009604499/functions/socket.html)
* [sys/types.h](https://pubs.opengroup.org/onlinepubs/009695399/basedefs/sys/types.h.html)
* [netdb.h](https://pubs.opengroup.org/onlinepubs/9699919799/basedefs/netdb.h.html)
* [arpa/inet.h](https://pubs.opengroup.org/onlinepubs/7908799/xns/arpainet.h.html)
* [netinet/in.h](https://pubs.opengroup.org/onlinepubs/000095399/basedefs/netinet/in.h.html)
* [signal.h](https://pubs.opengroup.org/onlinepubs/009604499/functions/signal.html)