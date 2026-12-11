using System.Text.Json.Nodes;

using Framework;

public class OngoingRequestExecutor : StatelessExecutor
{
	private int currentValue;
	private readonly JsonArray data = [];

	public override void Init(ExecutorSettings settings)
	{
		currentValue = 0;
	}

	public override void DoGet(HttpRequest request, HttpResponse response)
	{
		switch (currentValue)
		{
			case 0:
			case 1:
			case 2:
				data.Add(++currentValue);

				break;

			default:
				break;
		}

		if (currentValue == 3)
		{
			response.SetBody
			(
				new
				{
					data
				}
			);

			request.SetRequestState(RequestState.Complete);
		}
		else
		{
			request.SetRequestState(RequestState.inProgress);
		}
	}
}
