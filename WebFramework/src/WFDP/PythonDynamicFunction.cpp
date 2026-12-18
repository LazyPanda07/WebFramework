#include "WFDP/PythonDynamicFunction.h"

#ifdef __WITH_PYTHON_EXECUTORS__

#include "Utility/Utils.h"

namespace py = pybind11;

namespace framework
{
	PythonDynamicFunction::PythonDynamicFunction(void* cls)
	{
		py::gil_scoped_acquire gil;

		functor = (*static_cast<py::type*>(cls))();
	}

	std::string PythonDynamicFunction::operator ()(const json::JsonObject& arguments) const
	{
		py::gil_scoped_acquire gil;
		py::module_ json = py::module_::import("json");
		std::string argumentsString = static_cast<std::string>(arguments);

		try
		{
			return functor(json.attr("loads")(argumentsString.data()).cast<py::dict>()).cast<std::string>();
		}
		catch (const py::error_already_set& e)
		{
			utility::logAndThrowException<logging::message::dynamicFunctionException, logging::category::dynamicFunction>(argumentsString, e.what());
		}
		
		return "";
	}
}

#endif
