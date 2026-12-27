import json
import pathlib
import unittest
import inspect

from web_framework_api import *


def get_configuration():
    result = ""

    with open("multi_threaded_config.json", "r") as file:
        temp = file.read()

        for i in range(len(temp)):
            result += temp[i]

    return result


def create_config():
    return Config("multi_threaded_config.json")


class ConfigConstructors(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.config_from_path = create_config()
        cls.config_from_strings = Config(get_configuration(), str(pathlib.Path().resolve()))

    def test(self):
        self.assertEqual(self.config_from_path.get_raw_configuration(),
                         self.config_from_strings.get_raw_configuration())
        self.assertEqual(self.config_from_path.get_configuration(), self.config_from_strings.get_configuration())
        self.assertEqual(self.config_from_path.get_base_path(), self.config_from_strings.get_base_path())


class ConfigOverrideString(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.config = create_config()

    def test(self):
        self.config.override_configuration("webServerType", "threadPool", True)

        value = json.loads(self.config.get_configuration())["WebFramework"]["webServerType"]

        self.assertEqual(value, "threadPool")


class ConfigOverrideInteger(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.config = create_config()

    def test(self):
        self.config.override_configuration("cachingSize", 0, True)

        value = json.loads(self.config.get_configuration())["WebFramework"]["cachingSize"]

        self.assertEqual(value, 0)


class ConfigOverrideBool(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.config = create_config()

    def test(self):
        self.config.override_configuration("usingLogging", False, True)

        value = json.loads(self.config.get_configuration())["Logging"]["usingLogging"]

        self.assertFalse(value)


class ConfigOverrideStringArray(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.config = create_config()

    def test(self):
        self.config.override_configuration("loadSources", ["anotherSource"], True)

        value = json.loads(self.config.get_configuration())["WebFramework"]["loadSources"]

        self.assertEqual(value, ["anotherSource"])


class ConfigOverrideIntegerArray(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.config = create_config()

    def test(self):
        self.config.override_configuration("port", [15], True)

        value = json.loads(self.config.get_configuration())["WebServer"]["port"]

        self.assertEqual(value, [15])


class Log(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        cls.server = WebFramework("proxy_config.json")

    def test(self):
        self.assertTrue(set_log_verbosity(WebFrameworkLogVerbosity.VERBOSE))

        self.assertTrue(log_verbose(f"Verbose Python API {inspect.currentframe().f_back.f_lineno}", "LogPython"))
        self.assertTrue(log_info(f"Info Python API {inspect.currentframe().f_back.f_lineno}", "LogPython"))
        self.assertTrue(log_warning(f"Warning Python API {inspect.currentframe().f_back.f_lineno}", "LogPython"))
        self.assertTrue(log_error(f"Error Python API {inspect.currentframe().f_back.f_lineno}", "LogPython"))


if __name__ == '__main__':
    initialize_web_framework("./WebFramework")

    unittest.main()
