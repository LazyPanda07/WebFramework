namespace Framework;

using Framework.Databases;
using Framework.Exceptions;
using Framework.TaskBroker;
using Framework.Utility;
using System.Runtime.InteropServices;
using System.Text;
using System.Text.Json;
using System.Text.Json.Nodes;
using System.Xml.Linq;

public enum RequestState : byte
{
	inProgress = 1,
	Complete = 2
}

public sealed partial class HttpRequest(nint implementation)
{
	internal readonly IntPtr implementation = implementation;

	[UnmanagedFunctionPointer(CallingConvention.Cdecl)]
	private delegate void InitBufferCallback(nuint size, IntPtr buffer);

	[UnmanagedFunctionPointer(CallingConvention.Cdecl)]
	private delegate void FillBufferCallback(IntPtr data, nuint size, IntPtr buffer);

	[UnmanagedFunctionPointer(CallingConvention.Cdecl)]
	private delegate void AddKeyValueParameters
	(
		[MarshalAs(UnmanagedType.LPUTF8Str)] string key,
		[MarshalAs(UnmanagedType.LPUTF8Str)] string value,
		nuint index,
		IntPtr buffer
	);

	[UnmanagedFunctionPointer(CallingConvention.Cdecl)]
	private delegate void AddMultipartCallback
	(
		IntPtr name,
		IntPtr fileName,
		IntPtr contentType,
		IntPtr data,
		nuint dataSize,
		nuint index,
		IntPtr buffer
	);

	[UnmanagedFunctionPointer(CallingConvention.Cdecl)]
	private delegate IntPtr ChunkGeneratorCallback
	(
		IntPtr data,
		IntPtr size
	);

	internal struct InternalLargeData()
	{
		public IntPtr dataPart = IntPtr.Zero;
		public nuint size = 0;
		[MarshalAs(UnmanagedType.I1)]
		public bool isLastPacket = false;
	}

	[UnmanagedFunctionPointer(CallingConvention.Cdecl)]
	private delegate void AddChunkCallback(IntPtr chunk, nuint size, nuint index, IntPtr buffer);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial void deleteWebFrameworkString(IntPtr implementation);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial IntPtr getDataFromString(IntPtr implementation);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial IntPtr getJsonParserRawData(IntPtr implementation, ref IntPtr exception); // char*

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial void deleteWebFrameworkJsonParser(IntPtr implementation);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial IntPtr getRawParameters(IntPtr implementation, ref IntPtr exception); // char*

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial IntPtr getMethod(IntPtr implementation, ref IntPtr exception); // char*

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial IntPtr getVersion(IntPtr implementation, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial IntPtr getBody(IntPtr implementation, ref nuint bodySize, ref IntPtr exception); // char*

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial void setAttribute(IntPtr implementation, string name, string value, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial void setRequestState(IntPtr implementation, RequestState state, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial RequestState getRequestState(IntPtr implementation, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial IntPtr getAttribute(IntPtr implementation, string name, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial void deleteSession(IntPtr implementation, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial void removeAttribute(IntPtr implementation, string name, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial IntPtr getRequestJson(IntPtr implementation, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial IntPtr getRawRequest(IntPtr implementation, ref IntPtr exception); // char*

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial IntPtr getClientIpV4(IntPtr implementation, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial IntPtr getServerIpV4(IntPtr implementation, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial ushort getClientPort(IntPtr implementation, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial ushort getServerPort(IntPtr implementation, UInt64 index, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial ushort getCurrentPort(IntPtr implementation, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial void registerDynamicFunctionClass(IntPtr implementation, string functionName, string apiType, IntPtr functionClassName, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial void unregisterDynamicFunction(IntPtr implementation, string functionName, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	[return: MarshalAs(UnmanagedType.I1)]
	private static partial bool isDynamicFunctionRegistered(IntPtr implementation, string functionName, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial void getQueryParameters(IntPtr implementation, InitBufferCallback initQueryBuffer, AddKeyValueParameters addQueryParameter, IntPtr buffer, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial void getChunks(IntPtr implementation, InitBufferCallback initChunksBuffer, AddChunkCallback addChunk, IntPtr buffer, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial void getFile(IntPtr implementation, string filePath, FillBufferCallback fillBuffer, IntPtr buffer, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial void processStaticFile(IntPtr implementation, byte[] fileData, nuint size, string fileExtension, FillBufferCallback fillBuffer, IntPtr buffer, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial void processDynamicFile(IntPtr implementation, byte[] fileData, nuint size, IntPtr arguments, FillBufferCallback fillBuffer, IntPtr buffer, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial void getHeaders(IntPtr implementation, InitBufferCallback initHeadersBuffer, AddKeyValueParameters addHeader, IntPtr buffer, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial void getCookies(IntPtr implementation, InitBufferCallback initHeadersBuffer, AddKeyValueParameters addCookiee, IntPtr buffer, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial IntPtr getLargeData(IntPtr implementaion, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial void getMultiparts(IntPtr implementation, InitBufferCallback initMultipartsBuffer, AddMultipartCallback addMultipart, IntPtr buffer, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial void sendAssetFile(IntPtr implementation, string filePath, IntPtr response, IntPtr arguments, string fileName, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial void sendStaticFile(IntPtr implementation, string filePath, IntPtr response, string fileName, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial void sendDynamicFile(IntPtr implementation, string filePath, IntPtr response, IntPtr arguments, string fileName, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial void streamFile(IntPtr implementation, string filePath, IntPtr response, string fileName, nuint chunkSize, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial int getRouteIntegerParameter(IntPtr implementation, string routeParameterName, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial double getRouteDoubleParameter(IntPtr implementation, string routeParameterName, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial IntPtr getRouteStringParameter(IntPtr implementation, string routeParameterName, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial IntPtr getOrCreateDatabaseRequest(IntPtr implementation, string databaseName, string implementationName, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial IntPtr constructDatabaseRequest(IntPtr implementation, string databaseName, string constructData, string implementationName, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial IntPtr getDatabaseRequest(IntPtr implementation, string databaseName, string implementationName, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial IntPtr getOrCreateTableRequest(IntPtr implementation, string databaseName, string implementationName, string tableName, string createTableQuery, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial IntPtr getTableRequest(IntPtr implementation, string databaseName, string implementationName, string tableName, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial void sendChunks(IntPtr implementation, IntPtr response, ChunkGeneratorCallback generateChunk, IntPtr data, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial void sendFileChunks(IntPtr implementation, IntPtr response, string fileName, ChunkGeneratorCallback generateChunk, IntPtr data, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial void enqueueTask(IntPtr implementation, string messageBrokerName, IntPtr jsonObjectData, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	internal static partial void setExceptionData(IntPtr implementation, string errorMessage, int responseCode, string logCategory);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial IntPtr createJsonParserFromString(string jsonData, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial IntPtr createJsonParser(IntPtr jsonParserToCopy, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial IntPtr getJsonParserParsedData(IntPtr implementation, [MarshalAs(UnmanagedType.Bool)] bool weak, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling= StringMarshalling.Utf8)]
	private static partial IntPtr getToken(IntPtr implementation, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial IntPtr getTokenPayload(IntPtr implementation, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial IntPtr getWebFrameworkInstance(IntPtr implementation, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial IntPtr jsonObjectToString(IntPtr jsonObject, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial void deleteWebFrameworkJsonObject(IntPtr implementation);

	private static string GetStringData(IntPtr stringImplementation)
	{
		string result = Marshal.PtrToStringUTF8(getDataFromString(stringImplementation))!;

		deleteWebFrameworkString(stringImplementation);

		return result;
	}

	private static void ReadFileDataCallback(IntPtr data, nuint size, IntPtr buffer)
	{
		List<byte> result = (List<byte>)GCHandle.FromIntPtr(buffer).Target!;
		byte[] dataBytes = new byte[(int)size];

		Marshal.Copy(data, dataBytes, 0, dataBytes.Length);

		result.AddRange(dataBytes);
	}

	private static IntPtr GenerateChunkCallback(IntPtr data, IntPtr size)
	{
		GCHandle handle = GCHandle.FromIntPtr(data);
		ChunkGenerator generator = (ChunkGenerator)handle.Target!;
		bool finished = false;
		byte[] chunk = generator.Generate(ref finished);

		if (finished)
		{
			return IntPtr.Zero;
		}

		if (generator.currentBuffer != IntPtr.Zero)
		{
			Marshal.FreeHGlobal(generator.currentBuffer);
		}

		generator.currentBuffer = Marshal.AllocHGlobal(chunk.Length);

		Marshal.Copy(chunk, 0, generator.currentBuffer, chunk.Length);
		Marshal.WriteInt64(size, chunk.Length);

		return generator.currentBuffer;
	}

	/// <summary>
	/// Retrieves the raw parameter string associated with the current implementation.
	/// </summary>
	/// <returns>A UTF-8 encoded string containing the raw parameters. The string is never null.</returns>
	/// <exception cref="WebFrameworkException">Thrown if an error occurs while retrieving the raw parameters.</exception>
	public string GetRawParameters()
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr result = getRawParameters(implementation, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return Marshal.PtrToStringUTF8(result)!;
	}

	/// <summary>
	/// Gets the HTTP method (such as "GET", "POST", or "PUT") associated with the current request.
	/// </summary>
	/// <returns>A string representing the HTTP method of the request.</returns>
	/// <exception cref="WebFrameworkException">Thrown if an error occurs while retrieving the HTTP method.</exception>
	public string GetHttpMethod()
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr result = getMethod(implementation, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return Marshal.PtrToStringUTF8(result)!;
	}

	/// <summary>
	/// Gets the HTTP protocol version used by the current connection.
	/// </summary>
	/// <returns>A string representing the HTTP version (for example, "1.1").</returns>
	/// <exception cref="WebFrameworkException">Thrown if an error occurs while retrieving the HTTP version from the underlying implementation.</exception>
	public string GetHttpVersion()
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr result = getVersion(implementation, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return GetStringData(result);
	}

	/// <summary>
	/// Retrieves the body content of the current HTTP request as a UTF-8 encoded string.
	/// </summary>
	/// <returns>A string containing the HTTP request body. Returns an empty string if the request body is empty.</returns>
	/// <exception cref="WebFrameworkException">Thrown if an error occurs while retrieving the HTTP request body.</exception>
	public string GetHttpBody()
	{
		return GetHttpBody<string>();
	}

	public T GetHttpBody<T>() where T : class
	{
		static byte[] getBytes(IntPtr body, int bodySize)
		{
			byte[] result = new byte[bodySize];

			Marshal.Copy(body, result, 0, bodySize);

			return result;
		}

		IntPtr exception = IntPtr.Zero;
		nuint bodySize = 0;
		IntPtr body = getBody(implementation, ref bodySize, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		object result = typeof(T) switch
		{
			Type t when t == typeof(string) => Marshal.PtrToStringUTF8(body, (int)bodySize),
			Type t when t == typeof(byte[]) => getBytes(body, (int)bodySize),
			_ => throw new InvalidOperationException($"Wrong parameter type: {typeof(T).Name}. Only supports string, byte[]")
		};

		return (T)result;
	}

	/// <summary>
	/// Sets an HTTP attribute with the specified name and value for the current context.
	/// </summary>
	/// <param name="name">The name of the HTTP attribute to set. Cannot be null.</param>
	/// <param name="value">The value to assign to the HTTP attribute. Cannot be null.</param>
	/// <exception cref="WebFrameworkException">Thrown if an error occurs while setting the HTTP attribute.</exception>
	public void SetHttpAttribute(string name, string value)
	{
		IntPtr exception = IntPtr.Zero;

		setAttribute(implementation, name, value, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}
	}

	public void SetRequestState(RequestState state)
	{
		IntPtr exception = IntPtr.Zero;

		setRequestState(implementation, state, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}
	}

	/// <summary>
	/// Retrieves the value of the specified HTTP attribute by name.
	/// </summary>
	/// <param name="name">The name of the HTTP attribute to retrieve. Cannot be null.</param>
	/// <returns>A string containing the value of the specified HTTP attribute, or null if the attribute does not exist.</returns>
	/// <exception cref="WebFrameworkException">Thrown if an error occurs while retrieving the HTTP attribute.</exception>
	public string GetHttpAttribute(string name)
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr result = getAttribute(implementation, name, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return GetStringData(result);
	}

	/// <summary>
	/// Deletes the current HTTP session and releases all associated resources.
	/// </summary>
	/// <exception cref="WebFrameworkException">Thrown if an error occurs while deleting the HTTP session.</exception>
	public void DeleteHttpSession()
	{
		IntPtr exception = IntPtr.Zero;

		deleteSession(implementation, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}
	}

	/// <summary>
	/// Removes the HTTP attribute with the specified name from the current object.
	/// </summary>
	/// <param name="name">The name of the HTTP attribute to remove. Cannot be null.</param>
	/// <exception cref="WebFrameworkException">Thrown if an error occurs while removing the HTTP attribute.</exception>
	public void RemoveHttpAttribute(string name)
	{
		IntPtr exception = IntPtr.Zero;

		removeAttribute(implementation, name, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}
	}

	/// <summary>
	/// Retrieves the JSON content as a dictionary of property names and their corresponding JSON elements.
	/// </summary>
	/// <returns>A dictionary containing the JSON property names as keys and their associated <see
	/// cref="System.Text.Json.JsonElement"/> values. The dictionary will be empty if there are no properties.</returns>
	public Dictionary<string, JsonElement> GetJson()
	{
		return GetJson<Dictionary<string, JsonElement>>();
	}

	/// <summary>
	/// Deserializes the JSON response content to an object of the specified type.
	/// </summary>
	/// <typeparam name="T">The type to which the JSON response will be deserialized.</typeparam>
	/// <returns>An instance of type <typeparamref name="T"/> containing the deserialized data from the JSON response.</returns>
	/// <exception cref="WebFrameworkException">Thrown if an error occurs while retrieving or parsing the JSON response from the underlying web framework.</exception>
	/// <exception cref="Exception">Thrown if the JSON response cannot be deserialized to the specified type <typeparamref name="T"/>.</exception>
	public T GetJson<T>()
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr temp = getRequestJson(implementation, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		IntPtr jsonDataPtr = getJsonParserRawData(temp, ref exception);

		if (exception != IntPtr.Zero)
		{
			deleteWebFrameworkJsonParser(temp);

			throw new WebFrameworkException(exception);
		}

		string jsonData = Marshal.PtrToStringUTF8(jsonDataPtr)!;

		deleteWebFrameworkJsonParser(temp);

		T? result = JsonSerializer.Deserialize<T>(jsonData);

		return result == null ? throw new Exception($"Can't deserialize JSON: {jsonData}") : result;
	}

	public string GetHttpRawRequest()
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr result = getRawRequest(implementation, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return Marshal.PtrToStringUTF8(result)!;
	}

	public string GetClientIpV4()
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr result = getClientIpV4(implementation, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return GetStringData(result);
	}

	public string GetServerIpV4()
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr result = getServerIpV4(implementation, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return GetStringData(result);
	}

	public ushort GetClientPort()
	{
		IntPtr exception = IntPtr.Zero;
		ushort result = getClientPort(implementation, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return result;
	}

	/// <summary>
	/// 
	/// </summary>
	/// <param name="index">Port index from config or 0 if port is single value</param>
	/// <returns></returns>
	/// <exception cref="WebFrameworkException"></exception>
	public ushort GetServerPort(int index = 0)
	{
		IntPtr exception = IntPtr.Zero;
		ushort result = getServerPort(implementation, (ulong)index, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return result;
	}

	public ushort GetCurrentPort()
	{
		IntPtr exception = IntPtr.Zero;
		ushort result = getCurrentPort(implementation, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return result;
	}

	/// <summary>
	/// Register function that can be called from .wfdp files
	/// </summary>
	/// <typeparam name="T"></typeparam>
	/// <param name="functionName"></param>
	/// <exception cref="WebFrameworkException"></exception>
	public void RegisterDynamicFunction<T>(string functionName) where T : IDynamicFunction
	{
		IntPtr exception = IntPtr.Zero;
		string assemblyName = typeof(T).AssemblyQualifiedName!;
		byte[] assemblyBytes = Encoding.UTF8.GetBytes(assemblyName + '\0');
		IntPtr result = Marshal.AllocHGlobal(assemblyBytes.Length);

		Marshal.Copy(assemblyBytes, 0, result, assemblyBytes.Length);

		registerDynamicFunctionClass(implementation, functionName, "csharp", result, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}
	}

	/// <summary>
	/// Unregister function that can be used from .wfdp files
	/// </summary>
	/// <param name="functionName"></param>
	/// <exception cref="WebFrameworkException"></exception>
	public void UnregisterDynamicFunction(string functionName)
	{
		IntPtr exception = IntPtr.Zero;

		unregisterDynamicFunction(implementation, functionName, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}
	}

	/// <summary>
	/// Check if function with functionName registered for processing .wfdp files
	/// </summary>
	/// <param name="functionName"></param>
	/// <returns></returns>
	/// <exception cref="WebFrameworkException"></exception>
	public bool IsDynamicFunctionRegistered(string functionName)
	{
		IntPtr exception = IntPtr.Zero;
		bool result = isDynamicFunctionRegistered(implementation, functionName, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return result;
	}

	/// <summary>
	/// Get HTTP query parameters
	/// </summary>
	/// <returns></returns>
	/// <exception cref="WebFrameworkException"></exception>
	public IDictionary<string, string> GetQueryParameters()
	{
		IntPtr exception = IntPtr.Zero;
		Dictionary<string, string> queryParameters = [];
		GCHandle handle = GCHandle.Alloc(queryParameters);

		getQueryParameters
		(
			implementation,
			(nuint size, IntPtr buffer) =>
			{
				Dictionary<string, string> queryParameters = (Dictionary<string, string>)GCHandle.FromIntPtr(buffer).Target!;

				queryParameters.EnsureCapacity((int)size);
			},
			(string key, string value, nuint index, IntPtr buffer) =>
			{
				Dictionary<string, string> queryParameters = (Dictionary<string, string>)GCHandle.FromIntPtr(buffer).Target!;

				queryParameters[key] = value;
			},
			GCHandle.ToIntPtr(handle),
			ref exception
		);

		handle.Free();

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return queryParameters;
	}

	/// <summary>
	/// Get HTTP chunks
	/// </summary>
	/// <returns></returns>
	/// <exception cref="WebFrameworkException"></exception>
	public IList<byte[]> GetChunks()
	{
		IntPtr exception = IntPtr.Zero;
		List<byte[]> chunks = [];
		GCHandle handle = GCHandle.Alloc(chunks);

		getChunks
		(
			implementation,
			(nuint size, IntPtr buffer) =>
			{
				List<byte[]> chunks = (List<byte[]>)GCHandle.FromIntPtr(buffer).Target!;

				chunks.EnsureCapacity((int)size);
			},
			(IntPtr chunk, nuint size, nuint index, IntPtr buffer) =>
			{
				List<byte[]> chunks = (List<byte[]>)GCHandle.FromIntPtr(buffer).Target!;
				byte[] chunkBytes = new byte[(int)size];

				Marshal.Copy(chunk, chunkBytes, 0, chunkBytes.Length);

				chunks.Add(chunkBytes);
			},
			GCHandle.ToIntPtr(handle),
			ref exception
		);

		handle.Free();

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return chunks;
	}

	/// <summary>
	/// Load file from assets
	/// </summary>
	/// <param name="filePath"></param>
	/// <returns></returns>
	/// <exception cref="WebFrameworkException"></exception>
	public byte[] GetFile(string filePath)
	{
		IntPtr exception = IntPtr.Zero;
		List<byte> result = [];
		GCHandle handle = GCHandle.Alloc(result);

		getFile
		(
			implementation,
			filePath,
			ReadFileDataCallback,
			GCHandle.ToIntPtr(handle),
			ref exception
		);

		handle.Free();

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return [.. result];
	}

	/// <summary>
	/// Process static file such as .md
	/// </summary>
	/// <param name="fileData"></param>
	/// <param name="fileExtension"></param>
	/// <returns></returns>
	/// <exception cref="WebFrameworkException"></exception>
	public byte[] ProcessStaticFile(byte[] fileData, string fileExtension)
	{
		IntPtr exception = IntPtr.Zero;
		List<byte> result = [];
		GCHandle handle = GCHandle.Alloc(result);

		processStaticFile
		(
			implementation,
			fileData,
			(nuint)fileData.Length,
			fileExtension,
			ReadFileDataCallback,
			GCHandle.ToIntPtr(handle),
			ref exception
		);

		handle.Free();

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return [.. result];
	}

	/// <summary>
	/// Process dynamic files such as .wfdp
	/// </summary>
	/// <param name="fileData"></param>
	/// <param name="arguments"></param>
	/// <returns></returns>
	/// <exception cref="WebFrameworkException"></exception>
	public byte[] ProcessDynamicFile(byte[] fileData, JsonObject? arguments = null, JsonSerializerOptions? options = null)
	{
		IntPtr exception = IntPtr.Zero;
		List<byte> result = [];
		GCHandle handle = GCHandle.Alloc(result);
		IntPtr jsonParser = IntPtr.Zero;
		IntPtr jsonObjectData = IntPtr.Zero;

		if (arguments != null)
		{
			jsonParser = createJsonParserFromString(arguments.ToJsonString(options), ref exception);
		}
		else
		{
			jsonParser = createJsonParser(IntPtr.Zero, ref exception);
		}

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		jsonObjectData = getJsonParserParsedData(jsonParser, true, ref exception);

		if (exception != IntPtr.Zero)
		{
			deleteWebFrameworkJsonParser(jsonParser);

			throw new WebFrameworkException(exception);
		}

		processDynamicFile
		(
			implementation,
			fileData,
			(nuint)fileData.Length,
			jsonObjectData,
			ReadFileDataCallback,
			GCHandle.ToIntPtr(handle),
			ref exception
		);

		handle.Free();

		deleteWebFrameworkJsonParser(jsonParser);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return [.. result];
	}

	/// <summary>
	/// Get HTTP headers
	/// </summary>
	/// <returns></returns>
	/// <exception cref="WebFrameworkException"></exception>
	public IDictionary<string, string> GetHeaders()
	{
		IntPtr exception = IntPtr.Zero;
		Dictionary<string, string> result = [];
		GCHandle handle = GCHandle.Alloc(result);

		getHeaders
		(
			implementation,
			(nuint size, IntPtr buffer) =>
			{
				Dictionary<string, string> result = (Dictionary<string, string>)GCHandle.FromIntPtr(buffer).Target!;

				result.EnsureCapacity((int)size);
			},
			(string key, string value, nuint index, IntPtr buffer) =>
			{
				Dictionary<string, string> result = (Dictionary<string, string>)GCHandle.FromIntPtr(buffer).Target!;

				result[key] = value;
			},
			GCHandle.ToIntPtr(handle),
			ref exception
		);

		handle.Free();

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return result;
	}

	/// <summary>
	/// Get current chunk of data if input file size is too big
	/// </summary>
	/// <returns></returns>
	/// <exception cref="WebFrameworkException"></exception>
	public LargeData GetLargeData()
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr largeData = getLargeData(implementation, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		InternalLargeData data = Marshal.PtrToStructure<InternalLargeData>(largeData);
		LargeData result = new()
		{
			DataPart = new byte[data.size],
			IsLastPacket = data.isLastPacket
		};

		Marshal.Copy(data.dataPart, result.DataPart, 0, result.DataPart.Length);

		return result;
	}

	/// <summary>
	/// Get multiparts from data from form
	/// </summary>
	/// <returns></returns>
	/// <exception cref="WebFrameworkException"></exception>
	public IList<Multipart> GetMultiparts()
	{
		IntPtr exception = IntPtr.Zero;
		List<Multipart> result = [];
		GCHandle handle = GCHandle.Alloc(result);

		getMultiparts
		(
			implementation,
			(nuint size, IntPtr buffer) =>
			{
				List<Multipart> chunks = (List<Multipart>)GCHandle.FromIntPtr(buffer).Target!;

				chunks.EnsureCapacity((int)size);
			},
			(IntPtr name, IntPtr fileName, IntPtr contentType, IntPtr data, nuint dataSize, nuint index, IntPtr buffer) =>
			{
				List<Multipart> chunks = (List<Multipart>)GCHandle.FromIntPtr(buffer).Target!;

				Multipart multipart = new()
				{
					Name = Marshal.PtrToStringUTF8(name)!,
					Data = new byte[(int)dataSize],
				};

				if (fileName != IntPtr.Zero)
				{
					multipart.FileName = Marshal.PtrToStringUTF8(fileName);
				}

				if (contentType != IntPtr.Zero)
				{
					multipart.ContentType = Marshal.PtrToStringUTF8(contentType);
				}

				Marshal.Copy(data, multipart.Data, 0, multipart.Data.Length);

				chunks.Add(multipart);
			},
			GCHandle.ToIntPtr(handle),
			ref exception
		);

		handle.Free();

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return result;
	}

	/// <summary>
	/// Get cookies
	/// </summary>
	/// <returns></returns>
	/// <exception cref="WebFrameworkException"></exception>
	public IDictionary<string, string> GetCookies()
	{
		IntPtr exception = IntPtr.Zero;
		Dictionary<string, string> result = [];
		GCHandle handle = GCHandle.Alloc(result);

		getCookies
		(
			implementation,
			(nuint size, IntPtr buffer) =>
			{
				Dictionary<string, string> result = (Dictionary<string, string>)GCHandle.FromIntPtr(buffer).Target!;

				result.EnsureCapacity((int)size);
			},
			(string key, string value, nuint index, IntPtr buffer) =>
			{
				Dictionary<string, string> result = (Dictionary<string, string>)GCHandle.FromIntPtr(buffer).Target!;

				result[key] = value;
			},
			GCHandle.ToIntPtr(handle),
			ref exception
		);

		handle.Free();

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return result;
	}

	public RequestState GetRequest()
	{
		IntPtr exception = IntPtr.Zero;

		RequestState result = getRequestState(implementation, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return result;
	}

	/// <summary>
	/// Send file from assets
	/// </summary>
	/// <param name="filePath"></param>
	/// <param name="response"></param>
	/// <param name="arguments"></param>
	/// <param name="isBinary"></param>
	/// <param name="fileName">Optional parameter for specifying name of file in Content-Disposition HTTP header, ASCII name required</param>
	/// <exception cref="WebFrameworkException"></exception>
	public void SendAssetFile(string filePath, HttpResponse response, JsonObject? arguments = null, string? fileName = null, JsonSerializerOptions? options = null)
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr jsonParser = IntPtr.Zero;
		IntPtr jsonObjectData = IntPtr.Zero;

		if (arguments != null)
		{
			jsonParser = createJsonParserFromString(arguments.ToJsonString(options), ref exception);
		}
		else
		{
			jsonParser = createJsonParser(IntPtr.Zero, ref exception);
		}

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		jsonObjectData = getJsonParserParsedData(jsonParser, true, ref exception);

		if (exception != IntPtr.Zero)
		{
			deleteWebFrameworkJsonParser(jsonParser);

			throw new WebFrameworkException(exception);
		}

		sendAssetFile
		(
			implementation,
			filePath,
			response.implementation,
			jsonObjectData,
			fileName ?? "",
			ref exception
		);

		deleteWebFrameworkJsonParser(jsonParser);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}
	}

	/// <summary>
	/// Send static file from assets
	/// </summary>
	/// <param name="filePath"></param>
	/// <param name="response"></param>
	/// <param name="isBinary"></param>
	/// <param name="fileName">Optional parameter for specifying name of file in Content-Disposition HTTP header, ASCII name required</param>
	/// <exception cref="WebFrameworkException"></exception>
	public void SendStaticFile(string filePath, HttpResponse response, string? fileName = null)
	{
		IntPtr exception = IntPtr.Zero;

		sendStaticFile
		(
			implementation,
			filePath,
			response.implementation,
			fileName ?? "",
			ref exception
		);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}
	}

	/// <summary>
	/// Send dynamic file from assets
	/// </summary>
	/// <param name="filePath"></param>
	/// <param name="response"></param>
	/// <param name="arguments"></param>
	/// <param name="isBinary"></param>
	/// <param name="fileName">Optional parameter for specifying name of file in Content-Disposition HTTP header, ASCII name required</param>
	/// <exception cref="WebFrameworkException"></exception>
	public void SendDynamicFile(string filePath, HttpResponse response, JsonObject? arguments = null, string? fileName = null, JsonSerializerOptions? options = null)
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr jsonParser = IntPtr.Zero;
		IntPtr jsonObjectData = IntPtr.Zero;

		if (arguments != null)
		{
			jsonParser = createJsonParserFromString(arguments.ToJsonString(options), ref exception);
		}
		else
		{
			jsonParser = createJsonParser(IntPtr.Zero, ref exception);
		}

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		jsonObjectData = getJsonParserParsedData(jsonParser, true, ref exception);

		if (exception != IntPtr.Zero)
		{
			deleteWebFrameworkJsonParser(jsonParser);

			throw new WebFrameworkException(exception);
		}

		sendDynamicFile
		(
			implementation,
			filePath,
			response.implementation,
			jsonObjectData,
			(fileName ?? ""),
			ref exception
		);

		deleteWebFrameworkJsonParser(jsonParser);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}
	}

	/// <summary>
	/// Stream big file from assets
	/// </summary>
	/// <param name="filePath"></param>
	/// <param name="response"></param>
	/// <param name="fileName"></param>
	/// <param name="chunkSize"></param>
	/// <exception cref="WebFrameworkException"></exception>
	public void StreamFile(string filePath, HttpResponse response, string? fileName = null, int? chunkSize = null)
	{
		const nuint defaultChunkSize = 14 * 1024 * 1024;

		IntPtr exception = IntPtr.Zero;

		streamFile(implementation, filePath, response.implementation, fileName ?? "", chunkSize == null ? defaultChunkSize : (nuint)chunkSize, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}
	}

	/// <summary>
	/// Get value from route parameters such as /{string}/{int}/{double}
	/// </summary>
	/// <typeparam name="T"></typeparam>
	/// <param name="name"></param>
	/// <returns></returns>
	/// <exception cref="InvalidOperationException"></exception>
	/// <exception cref="WebFrameworkException"></exception>
	public T GetRouteParameter<T>(string name)
	{
		IntPtr exception = IntPtr.Zero;
		object result = typeof(T) switch
		{
			Type t when t == typeof(string) => Marshal.PtrToStringUTF8(getRouteStringParameter(implementation, name, ref exception))!,
			Type t when t.IsPrimitive && t != typeof(float) && t != typeof(double) => Convert.ChangeType(getRouteIntegerParameter(implementation, name, ref exception), typeof(T)),
			Type t when t == typeof(float) || t == typeof(double) => Convert.ChangeType(getRouteDoubleParameter(implementation, name, ref exception), typeof(T)),
			_ => throw new InvalidOperationException($"Wrong route parameter type: {typeof(T).Name}")
		};

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return (T)result;
	}

	public string? GetToken()
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr result = getToken(implementation, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		if (result == IntPtr.Zero)
		{
			return null;
		}

		return Marshal.PtrToStringUTF8(result);
	}

	public JsonObject? GetTokenPayload()
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr result = getTokenPayload(implementation, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		if (result == IntPtr.Zero)
		{
			return null;
		}

		IntPtr jsonString = jsonObjectToString(result, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		string jsonData = GetStringData(jsonString);

		deleteWebFrameworkJsonObject(result);

		return JsonNode.Parse(jsonData)!.AsObject();
	}

	public WebFramework GetWebFrameworkInstance()
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr result = getWebFrameworkInstance(implementation, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return new WebFramework(result);
	}

	/// <summary>
	/// Gets an existing database with the specified name or creates a new one if it does not exist.
	/// </summary>
	/// <param name="databaseName">The name of the database to retrieve or create. This parameter cannot be null or empty.</param>
	/// <returns>A Database object representing the specified database. If the database does not exist, a new one is created.</returns>
	public Database GetOrCreateDatabase(string databaseName)
	{
		return GetOrCreateDatabase<DefaultDatabase>(databaseName);
	}

	/// <summary>
	/// Gets an existing database with the specified name or creates a new one using the provided database implementation type.
	/// </summary>
	/// <remarks>This method ensures that a database with the specified name exists, creating it if necessary. The
	/// implementation type parameter determines the behavior and features of the resulting database.</remarks>
	/// <typeparam name="T">The type of the database implementation to use. Must implement the IDatabaseImplementation interface.</typeparam>
	/// <param name="databaseName">The name of the database to retrieve or create. This value cannot be null or empty.</param>
	/// <returns>A Database instance representing the created or retrieved database.</returns>
	/// <exception cref="WebFrameworkException">Thrown if an error occurs while attempting to get or create the database.</exception>
	public Database GetOrCreateDatabase<T>(string databaseName) where T : IDatabaseImplementation
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr result = getOrCreateDatabaseRequest(implementation, databaseName, T.ImplementationName, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return new(result);
	}

	/// <summary>
	/// Always create a new database instance
	/// </summary>
	/// <typeparam name="T">The type of the database implementation to use. Must implement the IDatabaseImplementation interface.</typeparam>
	/// <param name="databaseName">The name of the database to retrieve or create. This value cannot be null or empty.</param>
	/// <param name="constructData">Connect string or other construction data for database.</param>
	/// <returns>A Database instance representing the created or retrieved database.</returns>
	/// <exception cref="WebFrameworkException">Thrown if an error occurs while attempting to get or create the database.</exception>
	public Database ConstructDatabase<T>(string databaseName, string constructData) where T : IDatabaseImplementation
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr result = constructDatabaseRequest(implementation, databaseName, constructData, T.ImplementationName, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return new(result);
	}

	/// <summary>
	/// Retrieves the database instance associated with the specified database name.
	/// </summary>
	/// <remarks>Ensure that the database name provided is valid and corresponds to an existing database.</remarks>
	/// <param name="databaseName">The name of the database to retrieve. This parameter cannot be null or empty.</param>
	/// <returns>An instance of the Database class corresponding to the specified database name. Returns null if the database is not
	/// found.</returns>
	public Database GetDatabase(string databaseName)
	{
		return GetDatabase<DefaultDatabase>(databaseName);
	}

	/// <summary>
	/// Retrieves a database instance by name using the specified database implementation
	/// type.
	/// </summary>
	/// <remarks>Ensure that the type parameter T specifies a valid database implementation. This method may throw
	/// an exception if the database cannot be found or accessed.</remarks>
	/// <typeparam name="T">The type of database implementation to use. Must implement the IDatabaseImplementation interface.</typeparam>
	/// <param name="databaseName">The name of the database to retrieve. This parameter cannot be null or empty.</param>
	/// <returns>A Database instance representing the requested database, created using the specified implementation type.</returns>
	/// <exception cref="WebFrameworkException">Thrown if an error occurs while attempting to retrieve the database.</exception>
	public Database GetDatabase<T>(string databaseName) where T : IDatabaseImplementation
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr result = getDatabaseRequest(implementation, databaseName, T.ImplementationName, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return new(result);
	}

	/// <summary>
	/// Gets a table with the specified name from the given database, creating it if it does not exist using the provided
	/// SQL query.
	/// </summary>
	/// <remarks>This method ensures that the specified table exists in the database, creating it if necessary. The
	/// caller is responsible for providing a valid SQL query that defines the desired table schema.</remarks>
	/// <param name="databaseName">The name of the database in which to locate or create the table. Cannot be null or empty.</param>
	/// <param name="tableName">The name of the table to retrieve or create. Cannot be null or empty.</param>
	/// <param name="createTableQuery">The SQL query used to create the table if it does not already exist. Can be empty for getting existing table</param>
	/// <returns>A Table object representing the existing or newly created table in the specified database.</returns>
	public Table GetOrCreateTable(string databaseName, string tableName, string createTableQuery)
	{
		return GetOrCreateTable<DefaultDatabase>(databaseName, tableName, createTableQuery);
	}

	/// <summary>
	/// Gets an existing table or creates a new table in the specified database using the provided SQL query if the table
	/// does not already exist.
	/// </summary>
	/// <typeparam name="T">The type of database implementation to use. Must implement the IDatabaseImplementation interface.</typeparam>
	/// <param name="databaseName">The name of the database in which to create or retrieve the table.</param>
	/// <param name="tableName">The name of the table to create or retrieve.</param>
	/// <param name="createTableQuery">The SQL query used to create the table if it does not already exist. Can be empty for getting existing table</param>
	/// <returns>A Table object representing the existing or newly created table in the specified database.</returns>
	/// <exception cref="WebFrameworkException">Thrown if an error occurs while attempting to create or retrieve the table.</exception>
	public Table GetOrCreateTable<T>(string databaseName, string tableName, string createTableQuery) where T : IDatabaseImplementation
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr result = getOrCreateTableRequest(implementation, databaseName, T.ImplementationName, tableName, createTableQuery, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return new(result);
	}

	/// <summary>
	/// Retrieves a table with the specified name from the given database.
	/// </summary>
	/// <remarks>Ensure that both the database name and table name are valid and exist in the system to avoid
	/// exceptions.</remarks>
	/// <param name="databaseName">The name of the database from which to retrieve the table. This parameter cannot be null or empty.</param>
	/// <param name="tableName">The name of the table to retrieve. This parameter cannot be null or empty.</param>
	/// <returns>A Table object representing the specified table if it exists in the database; otherwise, null.</returns>
	public Table GetTable(string databaseName, string tableName)
	{
		return GetTable<DefaultDatabase>(databaseName, tableName);
	}

	/// <summary>
	/// Retrieves a table from the specified database using the provided table name.
	/// </summary>
	/// <remarks>Ensure that the database and table names are valid and exist in the specified database.</remarks>
	/// <typeparam name="T">Specifies the type of database implementation to use for the operation. Must implement the IDatabaseImplementation
	/// interface.</typeparam>
	/// <param name="databaseName">The name of the database from which to retrieve the table. This parameter cannot be null or empty.</param>
	/// <param name="tableName">The name of the table to retrieve. This parameter cannot be null or empty.</param>
	/// <returns>A Table object representing the requested table from the database.</returns>
	/// <exception cref="WebFrameworkException">Thrown if an error occurs while attempting to retrieve the table.</exception>
	public Table GetTable<T>(string databaseName, string tableName) where T : IDatabaseImplementation
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr result = getTableRequest(implementation, databaseName, T.ImplementationName, tableName, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return new(result);
	}

	/// <summary>
	/// Sends a sequence of data chunks to the specified HTTP response using the provided chunk generator.
	/// </summary>
	/// <remarks>This method allocates a handle for the chunk generator and ensures it is released after the
	/// operation completes. Any exceptions encountered during the sending process will result in a WebFrameworkException
	/// being thrown.</remarks>
	/// <param name="response">The HTTP response to which the data chunks will be sent. This parameter must be a valid and initialized response
	/// object.</param>
	/// <param name="generator">The chunk generator responsible for producing the data chunks to be sent. This parameter must not be null and
	/// should be configured to generate the desired output.</param>
	/// <exception cref="WebFrameworkException">Thrown if an error occurs during the chunk sending process.</exception>
	public void SendChunks(HttpResponse response, ChunkGenerator generator)
	{
		IntPtr exception = IntPtr.Zero;
		GCHandle handle = GCHandle.Alloc(generator);

		sendChunks(implementation, response.implementation, GenerateChunkCallback, GCHandle.ToIntPtr(handle), ref exception);

		handle.Free();

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}
	}

	/// <summary>
	/// Sends file data in chunks to the specified HTTP response using the provided chunk generator and file name.
	/// </summary>
	/// <remarks>This method manages the allocation and release of resources associated with the chunk generator.
	/// Ensure that the generator is properly configured before calling this method.</remarks>
	/// <param name="response">The HTTP response to which the file chunks are written.</param>
	/// <param name="generator">The chunk generator responsible for producing the file data to be sent.</param>
	/// <param name="fileName">The name of the file being sent, used for content disposition in the response.</param>
	/// <exception cref="WebFrameworkException">Thrown if an error occurs during the file chunk sending process.</exception>
	public void SendFileChunks(HttpResponse response, ChunkGenerator generator, string fileName)
	{
		IntPtr exception = IntPtr.Zero;
		GCHandle handle = GCHandle.Alloc(generator);

		sendFileChunks
		(
			implementation,
			response.implementation,
			fileName,
			GenerateChunkCallback,
			GCHandle.ToIntPtr(handle),
			ref exception
		);

		handle.Free();

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}
	}

	public void EnqueueTask<TaskBroker, TaskExecutorApi, TaskSerializer>(params object[] args)
		where TaskBroker : ITaskBroker
		where TaskSerializer : ITaskSerializer
		where TaskExecutorApi : ITaskExecutorApi
	{
		Type type = typeof(TaskSerializer);
		object? created = Activator.CreateInstance(type, args) ?? throw new Exception($"Can't create class: {type.Name}");
		TaskSerializer taskSerializer = (TaskSerializer)created;

		EnqueueTask<TaskBroker, TaskExecutorApi, TaskSerializer>(ref taskSerializer);
	}

	public void EnqueueTask<TaskBroker, TaskExecutorApi, TaskSerializer>(ref TaskSerializer taskSerializer)
		where TaskBroker : ITaskBroker
		where TaskSerializer : ITaskSerializer
		where TaskExecutorApi : ITaskExecutorApi
	{
		IntPtr exception = IntPtr.Zero;
		Dictionary<string, object> result = new()
		{
			["api"] = TaskExecutorApi.ImplementationName,
			["name"] = taskSerializer.TaskExecutorName,
			["arguments"] = taskSerializer
		};

		if (taskSerializer is IRabbitMqTaskSerializer rabbitMq)
		{
			result["queue"] = rabbitMq.QueueName;
		}

		IntPtr jsonParser = createJsonParserFromString(JsonSerializer.Serialize(result), ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		IntPtr jsonObjectData = getJsonParserParsedData(jsonParser, true, ref exception);

		if (exception != IntPtr.Zero)
		{
			deleteWebFrameworkJsonParser(jsonParser);

			throw new WebFrameworkException(exception);
		}

		enqueueTask(implementation, TaskBroker.ImplementationName, jsonObjectData, ref exception);

		if (exception != IntPtr.Zero)
		{
			deleteWebFrameworkJsonParser(jsonParser);

			throw new WebFrameworkException(exception);
		}

		deleteWebFrameworkJsonParser(jsonParser);
	}
}
