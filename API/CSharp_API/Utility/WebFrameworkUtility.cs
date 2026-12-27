namespace Framework.Utility;

using Framework.Exceptions;
using System.Runtime.InteropServices;
using System.Text.Json.Nodes;

public enum WebFrameworkLogVerbosity
{
	Verbose,
	Info,
	Warning,
	Error
}

public static partial class WebFrameworkUtility
{
	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial void deleteWebFrameworkString(IntPtr implementation);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial IntPtr getDataFromString(IntPtr implementation);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial IntPtr createJsonParserFromString(string jsonData, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial IntPtr getJsonParserParsedData(IntPtr implementation, [MarshalAs(UnmanagedType.Bool)] bool weak, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial void deleteWebFrameworkJsonParser(IntPtr implementation);

	[UnmanagedFunctionPointer(CallingConvention.Cdecl)]
	private delegate void ProgressCallback(float progress, [MarshalAs(UnmanagedType.LPUTF8Str)] string assetPath, IntPtr data);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial void generateBinaryAssetFile(string directoryPath, string prefixPath, string outputPath, ProgressCallback progressCallback, IntPtr data, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	private static partial IntPtr createJwtWithString(IntPtr data, long expirationTimeInMinutes, string jwtSecretVariableName, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial IntPtr createJwtWithContext(IntPtr data, long expirationTimeInMinutes, IntPtr frameworkInstance, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME)]
	private static partial IntPtr getSupportedFeatures(ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	[return: MarshalAs(UnmanagedType.I1)]
	private static partial bool logVerbose(string message, string category, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	[return: MarshalAs(UnmanagedType.I1)]
	private static partial bool logInfo(string message, string category, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	[return: MarshalAs(UnmanagedType.I1)]
	private static partial bool logWarning(string message, string category, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	[return: MarshalAs(UnmanagedType.I1)]
	private static partial bool logError(string message, string category, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	[return: MarshalAs(UnmanagedType.I1)]
	private static partial bool logFatalError(string message, string category, int exitCode, ref IntPtr exception);

	[LibraryImport(DLLHandler.LIBRARY_NAME, StringMarshalling = StringMarshalling.Utf8)]
	[return: MarshalAs(UnmanagedType.I1)]
	private static partial bool setLogVerbosity(int verbosity, ref IntPtr exception);

	private static string GetStringData(IntPtr stringImplementation)
	{
		string result = Marshal.PtrToStringUTF8(getDataFromString(stringImplementation))!;

		deleteWebFrameworkString(stringImplementation);

		return result;
	}

	public static IList<SqlValue> MakeSqlValues(params object[] args)
	{
		SqlValue[] array = new SqlValue[args.Length];

		for (int i = 0; i < array.Length; i++)
		{
			array[i] = new(args[i]);
		}

		return array;
	}

	public static void GenerateBinaryAssetFile(string directoryPath, string outputPath, Action<float, string, object?>? progressCallback = null, object? data = null, string? prefixPath = null)
	{
		IntPtr exception = IntPtr.Zero;
		GCHandle? handle = null;

		if (data != null)
		{
			handle = GCHandle.Alloc(data);
		}

		generateBinaryAssetFile
		(
			directoryPath,
			prefixPath ?? "",
			outputPath,
			(float progress, string assetPath, IntPtr data) =>
			{
				if (progressCallback != null)
				{
					object? temp = null;

					if (data != IntPtr.Zero)
					{
						temp = GCHandle.FromIntPtr(data).Target;
					}

					progressCallback(progress, assetPath, temp);
				}
			},
			handle != null ? GCHandle.ToIntPtr((GCHandle)handle) : IntPtr.Zero,
			ref exception
		);

		handle?.Free();

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}
	}

	public static string CreateJwt(JsonObject data, TimeSpan expirationTime, string jwtSecretVariableName = "JWT_SECRET")
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr jsonParser = createJsonParserFromString(data.ToJsonString(), ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		IntPtr jsonData = getJsonParserParsedData(jsonParser, true, ref exception);

		if (exception != IntPtr.Zero)
		{
			deleteWebFrameworkJsonParser(jsonParser);

			throw new WebFrameworkException(exception);
		}

		IntPtr result = createJwtWithString(jsonData, (long)expirationTime.TotalMinutes, jwtSecretVariableName, ref exception);

		if (exception != IntPtr.Zero)
		{
			deleteWebFrameworkJsonParser(jsonParser);

			throw new WebFrameworkException(exception);
		}

		deleteWebFrameworkJsonParser(jsonParser);

		return GetStringData(result);
	}

	public static string CreateJwt(JsonObject data, TimeSpan expirationTime, WebFramework frameworkInstance)
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr jsonParser = createJsonParserFromString(data.ToJsonString(), ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		IntPtr jsonData = getJsonParserParsedData(jsonParser, true, ref exception);

		if (exception != IntPtr.Zero)
		{
			deleteWebFrameworkJsonParser(jsonParser);

			throw new WebFrameworkException(exception);
		}

		IntPtr result = createJwtWithContext(jsonData, (long)expirationTime.TotalMinutes, frameworkInstance.implementation, ref exception);

		if (exception != IntPtr.Zero)
		{
			deleteWebFrameworkJsonParser(jsonParser);

			throw new WebFrameworkException(exception);
		}

		deleteWebFrameworkJsonParser(jsonParser);

		return GetStringData(result);
	}

	/// <summary>
	/// Get list of all supported optional features
	/// </summary>
	/// <returns></returns>
	public static string GetSupportedFeatures()
	{
		IntPtr exception = IntPtr.Zero;
		IntPtr result = getSupportedFeatures(ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return GetStringData(result);
	}

	/// <summary>
	/// Log verbose information
	/// </summary>
	/// <param name="message">Log message</param>
	/// <param name="category">Log category</param>
	/// <returns>true if logging is available</returns>
	/// <exception cref="WebFrameworkException"></exception>
	public static bool LogVerbose(string message, string category)
	{
		IntPtr exception = IntPtr.Zero;

		bool result = logVerbose(message, category, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return result;
	}

	/// <summary>
	/// Log some information
	/// </summary>
	/// <param name="message">Log message</param>
	/// <param name="category">Log category</param>
	/// <returns>true if logging is available</returns>
	/// <exception cref="WebFrameworkException"></exception>
	public static bool LogInfo(string message, string category)
	{
		IntPtr exception = IntPtr.Zero;

		bool result = logInfo(message, category, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return result;
	}

	/// <summary>
	/// Log warning
	/// </summary>
	/// <param name="message">Log message</param>
	/// <param name="category">Log category</param>
	/// <returns>true if logging is available</returns>
	/// <exception cref="WebFrameworkException"></exception>
	public static bool LogWarning(string message, string category)
	{
		IntPtr exception = IntPtr.Zero;

		bool result = logWarning(message, category, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return result;
	}

	/// <summary>
	/// Log error
	/// </summary>
	/// <param name="message">Log message</param>
	/// <param name="category">Log category</param>
	/// <returns>true if logging is available</returns>
	/// <exception cref="WebFrameworkException"></exception>
	public static bool LogError(string message, string category)
	{
		IntPtr exception = IntPtr.Zero;

		bool result = logError(message, category, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return result;
	}

	/// <summary>
	/// Log fatal error and exit program with exit code
	/// </summary>
	/// <param name="message">Log message</param>
	/// <param name="category">Log category</param>
	/// <param name="exitCode">Program exit code</param>
	/// <returns>true if logging is available</returns>
	/// <exception cref="WebFrameworkException"></exception>
	public static bool LogFatalError(string message, string category, int exitCode)
	{
		IntPtr exception = IntPtr.Zero;

		bool result = logFatalError(message, category, exitCode, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return result;
	}

	public static bool SetLogVerbosity(WebFrameworkLogVerbosity verbosity)
	{
		IntPtr exception = IntPtr.Zero;

		bool result = setLogVerbosity((int)verbosity, ref exception);

		if (exception != IntPtr.Zero)
		{
			throw new WebFrameworkException(exception);
		}

		return result;
	}
}
