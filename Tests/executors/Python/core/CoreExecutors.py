from typing import List

from web_framework_api import *

from TextGenerator import TextGenerator
from CustomFunction import CustomFunction


class HelloExecutor(StatelessExecutor):
    def __init__(self):
        super().__init__()

        self._value = 0

    def init(self, settings):
        self._value: int = settings.get_init_parameters()["number"]

    def do_get(self, request, response):
        self.do_query(request, response)

    def do_post(self, request, response) -> None:
        self.do_query(request, response)

    def do_head(self, request, response) -> None:
        self.do_query(request, response)

    def do_put(self, request, response) -> None:
        self.do_query(request, response)

    def do_delete(self, request, response) -> None:
        self.do_query(request, response)

    def do_patch(self, request, response) -> None:
        self.do_query(request, response)

    def do_connect(self, request, response) -> None:
        self.do_query(request, response)

    def do_query(self, request: HttpRequest, response: HttpResponse) -> None:
        response.set_body({
            "message": "Hello, World!",
            "number": self._value
        })


class LocalizationExecutor(StatelessExecutor):
    def do_get(self, request, response):
        response.set_body({
            "result": get_localized_string("./LocalizationData", "key", request.get_json()["language"])
        })


class AssetsExecutor(StatelessExecutor):
    def init(self, settings):
        settings.register_dynamic_function("customFunction", CustomFunction)

    def do_get(self, request, response):
        query_parameters = request.get_query_parameters()
        arguments = dict()

        if "data" in query_parameters:
            arguments["@print"] = {"data": query_parameters["data"]}
        elif "first" in query_parameters:
            data: List[int] = list()

            data.append(int(query_parameters["first"]))
            data.append(int(query_parameters["second"]))
            data.append(int(query_parameters["third"]))

            arguments["@customFunction"] = {"data": data}

        request.send_dynamic_file(f"{request.get_json()["fileName"]}.wfdp", response, arguments)

    def do_delete(self, request, response):
        request.unregister_dynamic_function("customFunction")


class ChunksExecutor(HeavyOperationStatelessExecutor):
    def do_get(self, request, response):
        generator = TextGenerator("Some information here")

        request.send_chunks(response, generator)

    def do_post(self, request, response):
        generator = TextGenerator("Some information here")

        request.send_file_chunks(response, "file.txt", generator)


class DownloadExecutor(HeavyOperationStatelessExecutor):
    def do_get(self, request, response):
        file_name = request.get_json()["fileName"]

        request.stream_file(file_name, response, file_name)


class DynamicResources(HeavyOperationStatelessExecutor):
    def do_get(self, request, response):
        file_data = request.get_file("page.md")

        response.set_body(request.process_static_file(file_data, ".md"))

    def do_post(self, request, response):
        file_data = request.get_file("print.wfdp")
        arguments = {
            "@print": request.get_json()
        }

        response.set_body(request.process_dynamic_file(file_data, arguments))


class UploadChunkedExecutor(HeavyOperationStatelessExecutor):
    def do_post(self, request, response):
        with open(request.get_headers()["File-Name"], "wb") as stream:
            for chunk in request.get_chunks():
                stream.write(chunk.encode("ascii"))

        response.set_response_code(ResponseCodes.CREATED)
        response.set_body("Finish uploading file")


class UploadMultipartExecutor(HeavyOperationStatelessExecutor):
    def do_post(self, request, response):
        for multipart in request.get_multiparts():
            with open(multipart.get_name(), "wb") as file:
                file.write(multipart.get_data().encode("ascii"))

        response.set_response_code(ResponseCodes.CREATED)
        response.set_body("Finish uploading file")


class UploadOctetStreamExecutor(StatefulExecutor):
    def __init__(self):
        super().__init__()

        self._stream = None

    def do_post(self, request, response):
        data, last = request.get_large_data()

        if self._stream is None:
            self._stream = open(request.get_headers()["File-Name"], "wb")

        self._stream.write(data)

        if last:
            self._stream.close()

            self._stream = None

            response.set_response_code(ResponseCodes.CREATED)
            response.set_body("Finish uploading file")


class TokenExecutor(StatelessExecutor):
    def do_get(self, request, response):
        payload = request.get_token_payload()

        if payload is None:
            return

        response.set_body(payload["userName"])


class TokenGiverExecutor(StatelessExecutor):
    def do_post(self, request, response):
        token = create_jwt({
            "userName": request.get_json()["userName"]
        },
            60
        )

        response.set_body({
            "token": token
        })


class OngoingRequestExecutor(StatefulExecutor):
    def __init__(self):
        super().__init__()

        self._current_value = 0
        self._data: List[int] = []

    def do_get(self, request: HttpRequest, response: HttpResponse) -> None:
        if self._current_value == 0 or self._current_value == 1 or self._current_value == 2:
            self._current_value += 1

            self._data.append(self._current_value)

        if self._current_value == 3:
            response.set_body({
                "data": self._data
            })

            request.set_request_state(RequestState.COMPLETE)
        else:
            request.set_request_state(RequestState.IN_PROGRESS)


class CookieExecutor(StatelessExecutor):
    def do_get(self, request: HttpRequest, response: HttpResponse) -> None:
        if "customCookie" in request.get_cookies():
            response.set_body(f"Cookie is received: {request.get_cookies()["customCookie"]}")
        else:
            response.add_cookie("customCookie", "customCookieValue")


class WebSocketEcho(WebSocketExecutor):
    def on_receive(self, frame):
        return frame.get_payload()
