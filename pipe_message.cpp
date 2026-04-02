#include <sys/wait.h>
#include <unistd.h>
#include <vector>
#include <iostream>
#include <string>
#include <array>
#include <algorithm>
 
std::string pipeRead(int pipefd)
{
    std::string message;
 
    // get a message (text) from pipe and put it in the variable "message"
    // use read, then build a std::string from the bytes
    char buffer[1024];
    ssize_t bytesRead = read(pipefd, buffer, sizeof(buffer) - 1);
    if (bytesRead > 0)
    {
        buffer[bytesRead] = '\0';
        message = buffer;
    }
 
    return message;
}
 
void pipeWrite(int pipefd, std::string message)
{
    // put the text from parameter message to the pipe
    // use write and message.c_str()
    write(pipefd, message.c_str(), message.size());
}
 
 
std::vector<std::array<int, 2>> createPipes(int count)
{
    std::vector<std::array<int, 2>> pipes;
 
    for (int i = 0; i < count; ++i)
    {
        std::array<int, 2> newPipe;
 
        int* data = newPipe.data(); // data is the pointer to the 2-element table of int
 
        // create a pipe and fill the table data
        if (pipe(data) == -1)
        {
            perror("Error creating pipe.");
            exit(EXIT_FAILURE);
        }
        pipes.push_back(newPipe);
    }
 
    return pipes;
}
 
int main(int argc, char* argv[])
{
    auto pipes = createPipes(1);
 
    if (fork() == 0)
    {
        // child
        close(pipes[0][0]); // close read end
        std::string message = "message sent through the pipe";
        pipeWrite(pipes[0][1], message);
        close(pipes[0][1]);
        _exit(0);
    }
    else
    {
        // parent
        close(pipes[0][1]); // close write end
        std::string message;
 
        // get data from the pipe (sent by a child process) and put it in the variable message
        message = pipeRead(pipes[0][0]);
        close(pipes[0][0]);
 
        std::cout << message << "\n";
        wait(nullptr);
    }
    return 0;
}