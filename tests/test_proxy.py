import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from gm import proxy_environment, ProxyError

class ProxyTests(unittest.TestCase):
    def test_single_system_proxy_replaces_stale_environment(self):
        env = proxy_environment({"HTTP_PROXY": "http://stale:1", "NO_PROXY": "*"}, True, "127.0.0.1:7897")
        for key in ("HTTP_PROXY", "HTTPS_PROXY", "http_proxy", "https_proxy", "ALL_PROXY"):
            self.assertEqual(env[key], "http://127.0.0.1:7897")
        self.assertEqual(env["NODE_USE_ENV_PROXY"], "1")
        self.assertNotIn("*", env["NO_PROXY"])
        self.assertEqual(env["npm_config_https_proxy"], env["HTTPS_PROXY"])
    def test_protocol_specific_proxy(self):
        env = proxy_environment({}, True, "http=127.0.0.1:8001;https=127.0.0.1:8002")
        self.assertEqual(env["HTTP_PROXY"], "http://127.0.0.1:8001")
        self.assertEqual(env["HTTPS_PROXY"], "http://127.0.0.1:8002")
    def test_no_silent_direct_fallback(self):
        for enabled, server in [(False, "127.0.0.1:7897"), (True, ""), (True, "socks=127.0.0.1:9")]:
            with self.subTest(enabled=enabled, server=server), self.assertRaises(ProxyError):
                proxy_environment({}, enabled, server)
    def test_proxy_url_validation(self):
        for server in ("http://", "javascript:bad", "http://proxy/path", "proxy:bad"):
            with self.subTest(server=server), self.assertRaises(ProxyError):
                proxy_environment({}, True, server)

if __name__ == "__main__":
    unittest.main()
