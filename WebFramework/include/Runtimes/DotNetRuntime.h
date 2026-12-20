#pragma once

#include "Runtime.h"

#include <concepts>

#include <Strings.h>

#ifdef __WITH_DOTNET_EXECUTORS__

#include <hostfxr.h>
#include <coreclr_delegates.h>

namespace framework::runtime
{
	template <typename T>
	concept FunctionPointer = 
		std::is_pointer_v<T> &&
		std::is_function_v<std::remove_pointer_t<T>>;

	class DotNetRuntime : public Runtime
	{
	public:
		static constexpr std::string_view runtimeName = ".net";

	public:
		using NativeString = std::filesystem::path;

	public:
		using HasExecutorSignature = bool(*)(const char* executorName);
		using HasWebSocketExecutorSignature = bool(*)(const char* executorName);
		using HasTaskExecutorSignature = bool(*)(const char* executorName);
		using DoMethodSignature = int(*)(void* executor, void* request, void* response);
		using CallDynamicFunctionSignature = char* (*)(void* dynamicFunction, const void* arguments);
		using FreeSignature = void(*)(void* implementation);
		using InitSignature = void(*)(void* executor, void* implementation);
		using CreateExecutorSignature = void* (*)(const char* executorName);
		using CreateWebSocketExecutorSignature = void* (*)(const char* executorName);
		using CreateTaskExecutorSignature = void* (*)(const char* executorName);
		using CreateDynamicFunctionSignature = void* (*)(const char* dynamicFunctionName);
		using CreateHeuristicFunctionSignature = void* (*)(const char* heuristicName, const char* ip, const char* port);
		using CreateHttpRequestSignature = void* (*)(void* implementation);
		using CreateHttpResponceSignature = void* (*)(void* implementation);
		using CreateExecutorSettingsSignature = void* (*)(const void* implementation);
		using GetExecutorTypeSignature = int(*)(void* implementation);
		using DestroySignature = void(*)(void* implementation);
		using EventSignature = void(*)(void* implementation);
		using CallHeuristicSignature = uint64_t(*)(void* implementation);
		using CallTaskExecutorSignature = void(*)(void* implementation, void* jsonObjectData, void* context);
		using CallWebSocketExecutorOnReceiveSignature = void(*)(void* implementation, void* frame, void(*sendData)(const uint8_t* data, uint64_t size, int32_t type, void* additionalData), void* additionalData);

	private:
		static std::filesystem::path getPathToRuntimeConfig();
		
		static void createRuntimeConfig();

		static std::filesystem::path getPathToApi();

	public:
		static NativeString getModuleName(const std::filesystem::path& modulePath);

		static NativeString getModuleName(std::string_view modulePath);

	private:
		::utility::strings::string_based_unordered_map<std::string> assemblyQualifiedNames;
		hostfxr_initialize_for_runtime_config_fn initialization;
		hostfxr_get_runtime_delegate_fn getRuntimeDelegate;
		hostfxr_close_fn close;
		hostfxr_handle handle;
		load_assembly_fn loadAssembly;
		get_function_pointer_fn getFunctionPointer;
		HMODULE runtimeLibrary;
		HasExecutorSignature hasExecutor;
		HasWebSocketExecutorSignature hasWebSocketExecutor;
		HasTaskExecutorSignature hasTaskExecutor;
		FreeSignature dotNetFree;
		FreeSignature dotNetDealloc;
		CreateExecutorSignature createExecutorFunction;
		CreateExecutorSignature createWebSocketExecutorFunction;
		CreateTaskExecutorSignature createTaskExecutorFunction;
		CreateHttpRequestSignature createHttpRequest;
		CreateHttpResponceSignature createHttpResponse;
		CreateExecutorSettingsSignature createExecutorSettingsFunction;
		InitSignature init;
		DoMethodSignature doPost;
		DoMethodSignature doGet;
		DoMethodSignature doHead;
		DoMethodSignature doPut;
		DoMethodSignature doDelete;
		DoMethodSignature doPatch;
		DoMethodSignature doOptions;
		DoMethodSignature doTrace;
		DoMethodSignature doConnect;
		DoMethodSignature doQuery;
		GetExecutorTypeSignature getExecutorTypeFunction;
		DestroySignature destroy;
		CreateDynamicFunctionSignature createDynamicFunction;
		CreateHeuristicFunctionSignature createHeuristic;
		CallDynamicFunctionSignature callDynamicFunction;
		EventSignature onStartHeuristic;
		EventSignature onEndHeuristic;
		CallHeuristicSignature callHeuristic;
		CallTaskExecutorSignature callTaskExecutor;
		CallWebSocketExecutorOnReceiveSignature callOnReceive;

	private:
		void loadFunctions(const std::filesystem::path& pathToSource);
		
		template<FunctionPointer T>
		void loadMethod(const NativeString& typeName, const NativeString& methodName, T& method);

	protected:
		void initializeWebFramework(const utility::LoadSource& source, std::string_view libraryPath) override;

	public:
		InitSignature getInit() const;

		DoMethodSignature getDoPost() const;

		DoMethodSignature getDoGet() const;

		DoMethodSignature getDoHead() const;

		DoMethodSignature getDoPut() const;

		DoMethodSignature getDoDelete() const;

		DoMethodSignature getDoPatch() const;

		DoMethodSignature getDoOptions() const;

		DoMethodSignature getDoTrace() const;

		DoMethodSignature getDoConnect() const;

		DoMethodSignature getDoQuery() const;

		GetExecutorTypeSignature getGetExecutorType() const;

		DestroySignature getDestroy() const;

		CreateDynamicFunctionSignature getCreateDynamicFunction() const;

		CreateHeuristicFunctionSignature getCreateHeuristic() const;

		CallDynamicFunctionSignature getCallDynamicFunction() const;

		EventSignature getOnStartHeuristic() const;

		EventSignature getOnEndHeuristic() const;

		CallHeuristicSignature getCallHeuristic() const;

		CallTaskExecutorSignature getCallTaskExecutor() const;

		CallWebSocketExecutorOnReceiveSignature getCallOnReceive() const;

	public:
		void free(void* implementation) const;

		void dealloc(void* allocatedMemory) const;

	public:
		DotNetRuntime();

		bool loadExecutor(std::string_view name, std::string_view route, const utility::LoadSource& source) override;

		bool loadWebSocketExecutor(std::string_view name, const utility::LoadSource& source) override;

		std::unique_ptr<Executor> createExecutor(std::string_view name) const override;

		std::unique_ptr<web_socket::WebSocketExecutor> createWebSocketExecutor(std::string_view name) const override;

		std::unique_ptr<task_broker::TaskExecutor> createTaskExecutor(std::string_view name, const utility::LoadSource& source) const override;

		void finishInitialization() override;

		void* createExecutorSettings(const void* implementation) const override;

		void* createHTTPRequest(framework::interfaces::IHttpRequest* request) const override;

		void* createHTTPResponse(framework::interfaces::IHttpResponse* response) const override;

		std::optional<std::string> loadSource(std::string_view pathToSource, utility::LoadSource& source) override;

		constexpr std::string_view getName() const override;

		~DotNetRuntime();
	};
}

#endif
