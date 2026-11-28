import 'web_framework_flutter_api_platform_interface.dart';

class WebFrameworkFlutterApi {
  Future<String?> getLibraryPath() async {
    return WebFrameworkFlutterApiPlatform.instance.getLibraryPath();
  }

  Future<String?> getAssetsPath() async {
    return WebFrameworkFlutterApiPlatform.instance.getAssetsPath();
  }
}
