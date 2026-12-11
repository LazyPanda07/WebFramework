from web_framework_api import *


def on_start(port: int):
    with open("start.txt", "w") as file:
        file.write("Server is running")

    print("Server is running")


if __name__ == '__main__':
    try:
        initialize_web_framework()

        server = WebFramework("config.json")

        server.start(True, on_start)
    except Exception as exception:
        print(exception)
