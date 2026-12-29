#include <executors/executor.h>

DEFINE_DEFAULT_EXECUTOR(CookieExecutor, STATELESS_EXECUTOR)

DEFINE_EXECUTOR_METHOD(CookieExecutor, GET_METHOD, request, response)
{
	cookie_t* cookies;
	size_t size;
	bool hasCookie = false;

	wf_get_cookies(request, &cookies, &size);

	for (size_t i = 0; i < size; i++)
	{
		if (!strcmp(cookies[i].key, "customCookie"))
		{
			char body[] = "Cookie is received: customCookieValue";

			wf_set_body(response, body, strlen(body));

			hasCookie = true;

			break;
		}
	}

	if (!hasCookie)
	{
		wf_add_http_response_cookie(response, "customCookie", "customCookieValue");
	}

	free(cookies);
}
