import argparse

from web_framework_api import *

def print_running_state(listen_port):
    print("Server is running...")

if __name__ == '__main__':
    parser = argparse.ArgumentParser()

    parser.add_argument("--config", required=True, type=str)
    parser.add_argument("--port", required=True, type=int)
    parser.add_argument("--useHTTPS", action=argparse.BooleanOptionalAction, default=False)

    args = parser.parse_args()

    try:
        initialize_web_framework("./WebFramework")

        config = Config(args.config)

        config.override_configuration("useHTTPS", args.useHTTPS, True)
        config.override_configuration("port", args.port, True)

        server = WebFramework(config)

        server.start(True, print_running_state)
    except WebFrameworkException as exception:
        print(exception)

        exit(-1)
