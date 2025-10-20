/******************************************************************************************************************/
/*                                                                                                                */
/* Project: IPK-project1                                                                                          */
/* Project description: TCP and UDP client used for server communication through PK Calculator Protocol (IPKCP).  */
/* Part: Client source code.                                                                                      */
/* Author: Pavel Balusek (xbalus03)                                                                               */
/* Last change date: 21.03.2023                                                                                   */
/*                                                                                                                */
/******************************************************************************************************************/

#include "ipkcpc.h"

// Extern variable for program argument value.
extern char *optarg;

// Global variables
int clientSocket, portNumber;
char *serverHostname = NULL;
NetMode mode = UNDEF_MODE;
struct sockaddr_in serverAddress;
char *line = NULL;
size_t len;
bool connected = false;

void receiveTCP()
{
    // Create buffer for a server response.
    char buf[BUFSIZE];

    // Zero message buffer.
    memset(buf, 0, BUFSIZE);

    // Receive tcp message from server.
    ssize_t bytes = recv(clientSocket, buf, BUFSIZE, 0);

    // If no bytes were recieved, it is an recieve error.
    if (bytes < 0)
    {
        receiveError();
    }

    // Print server response to stdout.
    fprintf(stdout, "%s", buf);
}

void sendTCP(char *buf, int size)
{
    // Sending TCP message to a host server.
    ssize_t bytes = send(clientSocket, buf, size, 0);

    // If no bytes were send, it is an send error.
    if (bytes < 0)
    {
        sendError();
    }
}

void clearMemory()
{
    // Deallocate server host name.
    if (serverHostname != NULL)
    {
        free(serverHostname);
    }

    // Deallocate line.
    if (line != NULL)
    {
        free(line);
    }

    // Closes tcp connection only if socket is setuped for TCP communication.
    if (mode == TCP_MODE)
    {
        // End connection with TCP server if connection
        if (connected)
        {
            // Send messages to
            sendTCP(TCP_DISCONNECT_COMMAND, sizeof(TCP_DISCONNECT_COMMAND));
            receiveTCP();
            connected = false;
        }

        // Close TCP socket.
        close(clientSocket);
    }
}

void endProgram()
{
    // Clear program memory.
    clearMemory();

    // Get status code.
    int status = getStatusCode();

    // Exit program with given status code.
    exit(status);
}

void interruptHandler(int sig)
{
    // End program during interrupt.
    endProgram();
}

void parseArgs(int argc, char **argv)
{
    int opt;

    // Using
    while ((opt = getopt(argc, argv, "h:p:m:")) != -1)
    {
        switch (opt)
        {
        case 'h':
            // Host argument.

            // Alloc space for server host name
            serverHostname = malloc(strlen(optarg) + 1);

            if (serverHostname == NULL)
            {
                // End program when allocation fails.
                allocError();
                endProgram();
            }

            // Copy server host name from argument.
            strcpy(serverHostname, optarg);
            break;
        case 'p':
            // Port argument.

            // Convert argument value to port number.
            portNumber = atoi(optarg);
            break;
        case 'm':
            // Mode argument.

            // Switch client mode based on mode argument value.
            if (strcmp(optarg, "tcp") == 0)
            {
                mode = TCP_MODE;
            }
            else if (strcmp(optarg, "udp") == 0)
            {
                mode = UDP_MODE;
            }

            break;
        default:
            // Program should accept only set types of arguments.
            // If argument is wrong, set error.
            argError(opt);
            endProgram();
            break;
        }
    }
}

void initSocket(SocketType socketType)
{
    struct hostent *he;

    // Get server address by using hostname.
    if ((he = gethostbyname(serverHostname)) == NULL)
    {
        // If there was an error during host search, end program.
        hostError(serverHostname);
        endProgram();
    }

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
}

void connectTCP()
{
    ssize_t nread;

    // Establish a connection with a given address using TCP protocol.
    if (connect(clientSocket, (const struct sockaddr *)&serverAddress, sizeof(serverAddress)) != 0)
    {
        // If connection could not be established, print error.
        connectError();
        endProgram();
    }

    connected = true;

    // Read all data from stdin line by line.
    while ((nread = getline(&line, &len, stdin)) != -1)
    {

        // Bonus correction to properly execute last command and keep command format.
        if (line[nread - 1] != '\n')
        {
            line[nread] = '\n';
            line[nread + 1] = '\0';
            nread += 1;
        }

        // Send read data using TCP connection.
        sendTCP(line, nread);

        // Check if send command was command ending TCP connection.
        if (strcmp(line, TCP_DISCONNECT_COMMAND) == 0)
        {
            // If such command was send, the client is disconnected.
            connected = false;
        }

        // Receive response from a TCP server.
        receiveTCP();
    }
}

void connectUDP()
{
    // Init variables.
    ssize_t nread;
    char buf[BUFSIZE];
    socklen_t serverlen = sizeof(serverAddress);

    // Read all data from stdin line by line.
    while ((nread = getline(&line, &len, stdin)) != -1)
    {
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

        // Send UDP packet to host address.
        ssize_t bytes = sendto(clientSocket, packet, packetSize + 1, 0, (struct sockaddr *)&serverAddress, serverlen);
        if (bytes < 0)
        {
            // Print error during packet sending.
            sendError();
        }

        // Zero buffer used for receiving message.
        memset(buf, 0, BUFSIZE);

        // Receive UDP packet from host address.
        bytes = recvfrom(clientSocket, buf, BUFSIZE, 0, (struct sockaddr *)&serverAddress, &serverlen);
        if (bytes < 0)
        {
            // Print error during packet receiving.
            receiveError();
        }

        // Decompiles data from response packet.
        int statusCode = buf[1];
        int length = buf[2];
        char message[length + 1];
        message[length] = '\0';
        memcpy(message, buf + (3 * CHAR_SIZE), length);

        if (!statusCode)
        {
            // Print successful result.
            fprintf(stdout, "OK:%s\n", message);
        }
        else
        {
            // Print unsuccessful result.
            fprintf(stdout, "ERR:%s\n", message);
        }
    }
}

int main(int argc, char *argv[])
{
    // Check set argument count.
    if (argc != 7)
    {
        // End program during an error.
        argError(argc);
        endProgram();
    }

    // Parse program arguments.
    parseArgs(argc, argv);

    // Allocate memory for data lines in stdin.
    len = BUFSIZE * sizeof(char);
    line = malloc(len);

    if (line == NULL)
    {
        // End program when allocation fails.
        allocError();
        endProgram();
    }

    // Set function to handle interrupt signal.
    signal(SIGINT, interruptHandler);

    if (mode == TCP_MODE)
    {
        // Send data using TCP protocol. 
        initSocket(SOCK_STREAM);
        connectTCP();
    }
    else if (mode == UDP_MODE)
    {
        // Send data using UDP protocol.
        initSocket(SOCK_DGRAM);
        connectUDP();
    }

    // End program and free memory.
    endProgram();
}