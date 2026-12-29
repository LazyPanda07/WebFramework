using Framework;

public class CookieExecutor : StatelessExecutor
{
	public override void DoGet(HttpRequest request, HttpResponse response)
	{
		IDictionary<string, string> cookies = request.GetCookies();

		if (cookies.TryGetValue("customCookie", out var cookie))
		{
			response.SetBody($"Cookie is received: {cookie}");
		}
		else
		{
			response.AddCookie("customCookie", "customCookieValue");
		}
	}
}
