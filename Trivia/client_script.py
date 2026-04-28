import socket
import json

SERVER_IP = "127.0.0.1"
SERVER_PORT = 6767

SIGNUP = 100
LOGIN = 101


def show_menu():
    print("1. Login")
    print("2. Signup")
    print("99. Exit")
    return input("Choose option: ")


def send_request(sock, code, data_dict):
    json_bytes = json.dumps(data_dict).encode('utf-8')  # turn json to bytes

    length = len(json_bytes)

    # create byte msg
    packet = bytearray()
    packet.append(code)
    packet += length.to_bytes(4, byteorder='big')
    packet += json_bytes

    sock.sendall(packet)


def receive_response(sock):
    data = sock.recv(1024)

    if not data:
        print("No response from server")
        return

    data.decode()
    start = data.find(" ") + 1
    end = data.find("}")

    result = data[start:end]
    return result


def handle_login(sock):
    username = input("Enter username: ")
    password = input("Enter password: ")

    data = {
        "username": username,
        "password": password
    }

    send_request(sock, LOGIN, data)
    code = receive_response(sock)
    if code == '0':
        print("user doesn't exist!")
    elif code == '1':
        print("wrong password!")
    elif code == '2':
        print("logged in!")
    else:
        print(code)


def handle_signup(sock):
    username = input("Enter username: ")
    password = input("Enter password: ")
    email = input("Enter email: ")

    data = {
        "username": username,
        "password": password,
        "email": email
    }

    send_request(sock, SIGNUP, data)
    receive_response(sock)
    code = receive_response(sock)
    if code == '0':
        print("failed to signup")
    elif code == '1':
        print("signed up successfully!")
    else:
        print(code)


def client():
    try:
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        sock.connect((SERVER_IP, SERVER_PORT))

        receive_response(sock)  # hello msg

        while True:
            choice = show_menu()

            if choice == "1":
                handle_login(sock)

            elif choice == "2":
                handle_signup(sock)

            elif choice == "99":
                print("Exiting...")
                break

            else:
                print("Invalid choice\n")

        sock.close()

    except Exception as e:
        print("Error:", e)


if __name__ == "__main__":
    client()
