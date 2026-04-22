import socket

SERVER_PORT = 2000
SERVER_IP = '127.0.0.1'


def client():
    try:
        client_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

        # connect to server
        server_address = (SERVER_IP, SERVER_PORT)
        client_socket.connect(server_address)

        # receive data
        data = client_socket.recv(1024)
        data = data.decode()
        print(data)

        # send message
        msg = "Hello"
        if data == "Hello":
            client_socket.sendall(msg.encode())

        client_socket.close()

    except Exception as e:
        print("Error: ", e)


def main():
    client()


if __name__ == '__main__':
    main()
