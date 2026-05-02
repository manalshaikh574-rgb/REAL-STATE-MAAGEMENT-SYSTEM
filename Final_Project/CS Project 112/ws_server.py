import socket
from brain import get_response

# ---------- Server ----------

# Create TCP socket using IPv4 and stream connection
sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

# Server configuration
# localhost -> local machine
# 10000 -> port number
server_address = ('localhost', 10000)

# Bind socket with address and port
sock.bind(server_address)

# Display server startup message
print('Starting up on %s port %s' % server_address)

# Start listening for incoming client connections
sock.listen(1)

# Server runs continuously
while True:

    # Waiting for client connection
    print("Waiting for a connection")

    # Accept incoming connection
    connection, client_address = sock.accept()

    try:

        # Connection established successfully
        print("Connection Established: ", client_address)

        # Keep receiving messages from connected client
        while True:

            # Receive data from client
            data = connection.recv(1600)

            # Check if data was received
            if data:

                # Decode bytes into string format
                message = data.decode('utf-8')

                # Print user query/problem
                print("User Problem: ", message)

                # Generate AI response using brain.py
                reply = get_response(message)

                # Send encoded response back to client
                connection.sendall(reply.encode('utf-8'))

            else:

                # No data means client disconnected
                print("No more data from", client_address)

                break

    finally:

        # Close client connection safely
        connection.close()