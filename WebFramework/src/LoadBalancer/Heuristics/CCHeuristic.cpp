#include "LoadBalancer/Heuristics/CCHeuristic.h"

#include "Utility/Sources.h"
#include "Utility/Utils.h"

namespace framework::load_balancer
{
	CCHeuristic::CCHeuristic(std::string_view ip, std::string_view port, std::string_view heuristicName, HMODULE handle)
	{
		CreateHeuristicFunction creator = utility::load<CreateHeuristicFunction>(handle, std::format("create_{}_cc_heuristic", heuristicName));

		if (!creator)
		{
			utility::logAndThrowException<logging::message::cantFindCCHeuristic, logging::category::ccHeuristic>(heuristicName);
		}

		implementation = creator(ip.data(), port.data());

		if (!implementation)
		{
			utility::logAndThrowException<logging::message::cantCreateCCHeuristic, logging::category::ccHeuristic>(heuristicName);
		}

		initFunction = utility::load<InitSignature>(handle, std::format("web_framework_cc_heuristic_init_{}", heuristicName));
		onStartFunction = utility::load<OnStartSignature>(handle, std::format("web_framework_cc_heuristic_on_start_{}", heuristicName));
		onEndFunction = utility::load<OnEndSignature>(handle, std::format("web_framework_cc_heuristic_on_end_{}", heuristicName));
		getIpFunction = utility::load<GetIpSignature>(handle, std::format("web_framework_cc_heuristic_get_ip_{}", heuristicName));
		getPortFunction = utility::load<GetPortSignature>(handle, std::format("web_framework_cc_heuristic_get_port_{}", heuristicName));
		operatorFunction = utility::load<OperatorSignature>(handle, std::format("web_framework_cc_heuristic_operator_{}", heuristicName), true);
		deleteHeuristicFunction = utility::load<DeleteHeuristicSignature>(handle, std::format("web_framework_cc_delete_heuristic_{}", heuristicName), true);

		if (initFunction)
		{
			initFunction(this);
		}

		if (!onStartFunction)
		{
			onStartFunction = [](void*) {};
		}

		if (!onEndFunction)
		{
			onEndFunction = [](void*) {};
		}

		this->ip = getIpFunction(implementation);
		this->port = getPortFunction(implementation);
	}

	uint64_t CCHeuristic::operator ()() const
	{
		return operatorFunction(implementation);
	}

	void CCHeuristic::onStart()
	{
		return onStartFunction(implementation);
	}

	void CCHeuristic::onEnd()
	{
		return onEndFunction(implementation);
	}

	const std::string& CCHeuristic::getIp() const
	{
		return ip;
	}

	const std::string& CCHeuristic::getPort() const
	{
		return port;
	}

	CCHeuristic::~CCHeuristic()
	{
		deleteHeuristicFunction(implementation);
	}
}
