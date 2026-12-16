using System.Text.Json.Nodes;

using CoreExecutors;
using Framework;

public class AssetsExecutor : StatelessExecutor
{
	public override void Init(ExecutorSettings settings)
	{
		settings.RegisterDynamicFunction<CustomFunction>("customFunction");
	}

	public override void DoGet(HttpRequest request, HttpResponse response)
	{
		IDictionary<string, string> queryParameters = request.GetQueryParameters();
		string fileName = request.GetJson()["fileName"].GetString()!;
		JsonObject arguments = [];

		if (queryParameters.TryGetValue("data", out string? data))
		{
			arguments["@print"] = new JsonObject()
			{
				["data"] = data
			};
		}
		else if (queryParameters.ContainsKey("first"))
		{
			JsonArray jsonData = [];

			jsonData.Add(int.Parse(queryParameters["first"]));
			jsonData.Add(int.Parse(queryParameters["second"]));
			jsonData.Add(int.Parse(queryParameters["third"]));

			arguments["@customFunction"] = new JsonObject()
			{
				["data"] = jsonData
			};
		}

		request.SendDynamicFile($"{fileName}.wfdp", response, arguments);
	}

	public override void DoDelete(HttpRequest request, HttpResponse response)
	{
		request.UnregisterDynamicFunction("customFunction");
	}
}
