import 'dart:async';
import 'dart:ffi';

import 'package:ffi/ffi.dart';
import 'package:web_framework_flutter_api/dll_handler.dart';
import 'package:web_framework_flutter_api/web_framework_exception.dart';
import 'package:web_framework_flutter_api/web_framework_signatures.dart';

import 'config.dart';

/// Web server
class WebFramework {
  final Pointer<Void> _implementation;
  final DllHandler _handler;

  WebFramework._constructor(this._implementation, this._handler);

  /// Get WebFramework version
  ///
  /// String representation of version in format {major}.{minor}.{patch}
  static Future<String> getWebFrameworkVersion() async {
    DllHandler handler = await DllHandler.create();

    return handler.instance.lookupFunction<GetWebFrameworkVersion, GetWebFrameworkVersion>("getWebFrameworkVersion")().toDartString();
  }

  /// Create WebFramework
  ///
  /// [configPath] Path to *.json config
  static Future<WebFramework> fromPath(String configPath) async {
    DllHandler handler = await DllHandler.create();

    configPath = "${handler.assetsPath}/$configPath";

    Pointer<Pointer<Void>> exception = WebFrameworkException.createException();
    Pointer<Utf8> data = configPath.toNativeUtf8();
    CreateWebFrameworkFromPath function = handler.instance.lookupFunction<CreateWebFrameworkFromPath, CreateWebFrameworkFromPath>("createWebFrameworkFromPath");

    Pointer<Void> implementation = function.call(data, exception);

    malloc.free(data);

    WebFrameworkException.checkException(exception, handler);

    return WebFramework._constructor(implementation, handler);
  }

  /// Create WebFramework
  ///
  /// [serverConfiguration] *.json config file content
  ///
  /// [applicationDirectory] Working directory
  static Future<WebFramework> fromString(String serverConfiguration, String applicationDirectory) async {
    DllHandler handler = await DllHandler.create();
    applicationDirectory = "${handler.assetsPath}/$applicationDirectory";

    Pointer<Pointer<Void>> exception = WebFrameworkException.createException();
    Pointer<Utf8> serverConfigurationData = serverConfiguration.toNativeUtf8();
    Pointer<Utf8> applicationDirectoryData = applicationDirectory.toNativeUtf8();
    CreateWebFrameworkFromString function = handler.instance.lookupFunction<CreateWebFrameworkFromString, CreateWebFrameworkFromString>("createWebFrameworkFromString");

    Pointer<Void> implementation = function.call(serverConfigurationData, applicationDirectoryData, exception);

    malloc.free(serverConfigurationData);
    malloc.free(applicationDirectoryData);

    WebFrameworkException.checkException(exception, handler);

    return WebFramework._constructor(implementation, handler);
  }

  /// Create WebFramework
  ///
  /// [config] Config instance
  static Future<WebFramework> fromConfig(Config config) async {
    DllHandler handler = await DllHandler.create();
    Pointer<Pointer<Void>> exception = WebFrameworkException.createException();

    CreateWebFrameworkFromConfig function = handler.instance.lookupFunction<CreateWebFrameworkFromConfig, CreateWebFrameworkFromConfig>("createWebFrameworkFromConfig");

    Pointer<Void> implementation = function.call(config.implementation, exception);

    WebFrameworkException.checkException(exception, handler);

    return WebFramework._constructor(implementation, handler);
  }

  /// Start server
  Future<void> start() async {
    Pointer<Pointer<Void>> exception = WebFrameworkException.createException();
    StartWebFrameworkServerDart function = _handler.instance.lookupFunction<StartWebFrameworkServerC, StartWebFrameworkServerDart>("startWebFrameworkServer");

    function.call(_implementation, false, Pointer.fromAddress(0), exception);

    WebFrameworkException.checkException(exception, _handler);
  }

  /// Stop server
  Future<void> stop() async {
    Pointer<Pointer<Void>> exception = WebFrameworkException.createException();
    StopWebFrameworkServerDart function = _handler.instance.lookupFunction<StopWebFrameworkServerC, StopWebFrameworkServerDart>("stopWebFrameworkServer");

    function.call(_implementation, true, exception);

    WebFrameworkException.checkException(exception, _handler);
  }

  /// Is server running
  bool isServerRunning() {
    Pointer<Pointer<Void>> exception = WebFrameworkException.createException();
    IsServerRunningDart function = _handler.instance.lookupFunction<IsServerRunningC, IsServerRunningDart>("isServerRunning");

    bool result = function.call(_implementation, exception);

    WebFrameworkException.checkException(exception, _handler);

    return result;
  }

  void dispose() {
    _handler.deleteWebFramework(_implementation);

    _handler.dispose();
  }
}
