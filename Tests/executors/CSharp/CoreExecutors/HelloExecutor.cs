using Framework;

public class HelloExecutor : StatelessExecutor
{
	private int value;

	public override void Init(ExecutorSettings executorSettings)
	{
		value = executorSettings.GetInitParameters()["number"].GetInt32();
	}

	public override void DoGet(HttpRequest request, HttpResponse response)
	{
		DoQuery(request, response);
	}

	public override void DoPost(HttpRequest request, HttpResponse response)
	{
		DoQuery(request, response);
	}

	public override void DoHead(HttpRequest request, HttpResponse response)
	{
		DoQuery(request, response);
	}

	public override void DoPut(HttpRequest request, HttpResponse response)
	{
		DoQuery(request, response);
	}

	public override void DoDelete(HttpRequest request, HttpResponse response)
	{
		DoQuery(request, response);
	}

	public override void DoPatch(HttpRequest request, HttpResponse response)
	{
		DoQuery(request, response);
	}

	public override void DoConnect(HttpRequest request, HttpResponse response)
	{
		DoQuery(request, response);
	}

    public override void DoQuery(HttpRequest request, HttpResponse response)
    {
		response.SetBody
		(
			new
			{
				message = "Hello, World!",
				number = value
			}
		);
	}
}
