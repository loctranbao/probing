import socket
import random
import time

# Target server details
SERVER_IP = "127.0.0.1"
SERVER_PORT = 8080

# Create a UDP socket (AF_INET = IPv4, SOCK_DGRAM = UDP)
with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as client_socket:
    for i in range(1):
        # Send data (must be encoded to bytes)
        client_socket.sendto(i.to_bytes(), (SERVER_IP, SERVER_PORT))
        print(f"Sent: {i} to server")
        time.sleep(random.randint(1, 10) * 0.01)
