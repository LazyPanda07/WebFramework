#include "include/web_framework_flutter_api/web_framework_flutter_api_plugin.h"

#include <flutter_linux/flutter_linux.h>
#include <gtk/gtk.h>
#include <sys/utsname.h>
#include <unistd.h>

#include <cstring>
#include <filesystem>
#include <vector>

#include "web_framework_flutter_api_plugin_private.h"

static std::filesystem::path getCurrentPath();

#define WEB_FRAMEWORK_FLUTTER_API_PLUGIN(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST((obj), web_framework_flutter_api_plugin_get_type(), \
                              WebFrameworkFlutterApiPlugin))

struct _WebFrameworkFlutterApiPlugin {
    GObject parent_instance;
};

G_DEFINE_TYPE(WebFrameworkFlutterApiPlugin, web_framework_flutter_api_plugin, g_object_get_type()
)

// Called when a method call is received from Flutter.
static void web_framework_flutter_api_plugin_handle_method_call(WebFrameworkFlutterApiPlugin * self,
                                                                FlMethodCall * method_call) {
    g_autoptr(FlMethodResponse)
    response = nullptr;

    const gchar *method = fl_method_call_get_name(method_call);

    if (strcmp(method, "getLibraryPath") == 0) {
        response = getLibraryPath();
    } else if (strcmp(method, "getAssetsPath") == 0) {
        response = getAssetsPath();
    } else {
        response = FL_METHOD_RESPONSE(fl_method_not_implemented_response_new());
    }

    fl_method_call_respond(method_call, response, nullptr);
}

FlMethodResponse *getLibraryPath() {
    std::filesystem::path currentPath = getCurrentPath() / "lib" / "libWebFramework.so";

    g_autofree
    gchar *data = g_strdup_printf("%s", currentPath.string().data());
    g_autoptr(FlValue)

    result = fl_value_new_string(data);

    return FL_METHOD_RESPONSE(fl_method_success_response_new(result));
}

FlMethodResponse *getAssetsPath() {
    std::filesystem::path currentPath = getCurrentPath() / "data" / "flutter_assets" / "assets";

    g_autofree
    gchar *data = g_strdup_printf("%s", currentPath.string().data());
    g_autoptr(FlValue)

    result = fl_value_new_string(data);

    return FL_METHOD_RESPONSE(fl_method_success_response_new(result));
}

static void web_framework_flutter_api_plugin_dispose(GObject *object) {
    G_OBJECT_CLASS(web_framework_flutter_api_plugin_parent_class)->dispose(object);
}

static void web_framework_flutter_api_plugin_class_init(WebFrameworkFlutterApiPluginClass *klass) {
    G_OBJECT_CLASS(klass)->dispose = web_framework_flutter_api_plugin_dispose;
}

static void web_framework_flutter_api_plugin_init(WebFrameworkFlutterApiPlugin * self) {}

static void method_call_cb(FlMethodChannel *channel, FlMethodCall *method_call,
                           gpointer user_data) {
    WebFrameworkFlutterApiPlugin * plugin = WEB_FRAMEWORK_FLUTTER_API_PLUGIN(user_data);
    web_framework_flutter_api_plugin_handle_method_call(plugin, method_call);
}

void web_framework_flutter_api_plugin_register_with_registrar(FlPluginRegistrar *registrar) {
    WebFrameworkFlutterApiPlugin * plugin = WEB_FRAMEWORK_FLUTTER_API_PLUGIN(
            g_object_new(web_framework_flutter_api_plugin_get_type(), nullptr));

    g_autoptr(FlStandardMethodCodec)
    codec = fl_standard_method_codec_new();
    g_autoptr(FlMethodChannel)
    channel =
            fl_method_channel_new(fl_plugin_registrar_get_messenger(registrar),
                                  "web_framework_flutter_api",
                                  FL_METHOD_CODEC(codec));
    fl_method_channel_set_method_call_handler(channel, method_call_cb,
                                              g_object_ref(plugin),
                                              g_object_unref);

    g_object_unref(plugin);
}

std::filesystem::path getCurrentPath() {
    std::vector<char> buffer(4096);
    ssize_t len = readlink("/proc/self/exe", buffer.data(), buffer.size());

    if (len == -1 || static_cast<size_t>(len) == buffer.size()) {
        return {};
    }

    std::filesystem::path realPath(buffer.data());

    return realPath.remove_filename();
}
