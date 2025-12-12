# Concurrent Servers

This project will involve concurrent servers adhering to multiple different
models. This will allow us to get a better understanding of the scalability
and ease of use each model provides.
All servers here will be stateful, the gist of which is that along with the data
received by the client the server shall also maintain its own internal state,
this state along with the data received from the client shall describe the
actions which the server will take.

### Task

All our servers will be quite simple in this repository their task will be as
follows:
- Wait for a new client to connect
- Once a client connects the server sends it a * character and enters a
'wait for message' state
- In this state the server ignores all client messages until the client sends a
^ character
- Once the server receives this it enters an 'in message' state here, it echoes
back every byte the client sends incrimenting each byte by one.
- Once the client sends a $ sign the server ends the 'in message' state and goes
back to the previous 'wait for message state'
- At this point the client is free to drop the connection

Note: ^ and $ serve as delimiters and are not echoed back to client

### Server Models
- Sequential Server: Our first server (unlike the others) will be a sequential
one implemented in C without much external support of libraries. This will not
be concurrent however it will help us establish a baseline. This server will not
listen for any incoming connections until the current connection is dropped by
the client.

### Creating Clients

- You can run the ```create-clients.py``` file to create sample clients with
logging for testing the server the instructions for the same can be accessed with
--help command

### Credits
- This project is a learning endeavour all files are in part if not fully
sourced from:
[Github: eliben/blog-code](https://github.com/eliben/code-for-blog)
- The learning materials for this are found at:
[The Green Place Blog](https://eli.thegreenplace.net/2017/concurrent-servers-part-1-introduction/)
