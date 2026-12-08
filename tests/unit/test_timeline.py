import json
import tempfile
import unittest
from pathlib import Path

from archsearch.simulation.timeline import timeline_html, write_timeline
from tests.unit.test_workload_dsl import EXAMPLE


class TimelineTests(unittest.TestCase):
    def compiled(self):
        return EXAMPLE["make_workload"]().compile(EXAMPLE["make_architecture"](), EXAMPLE["make_mapping"]())

    def test_embedded_trace_roundtrip_and_context(self):
        result = self.compiled().run()
        html = timeline_html(result)
        payload = html.split('<script id="trace-data" type="application/json">', 1)[1].split("</script>", 1)[
            0
        ]
        self.assertEqual(json.loads(payload), result)
        self.assertEqual(result["tasks"]["t3"]["source_context"][-1]["indices"], [0])
        self.assertEqual(result["tasks"]["t7"]["source_context"][-1]["indices"], [1])
        self.assertIn("t0", result["tasks"]["t2"]["completion_dependencies"])
        self.assertNotIn("<script src=", html)

    def test_script_injection_escaped(self):
        result = dict(seconds=0, trace=[], workload="</script><script>alert(1)</script>")
        html = timeline_html(result)
        self.assertNotIn(result["workload"], html)
        self.assertIn("\\u003c/script", html)

    def test_export_api_preserves_timings(self):
        compiled = self.compiled()
        expected = compiled.run()
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "nested/trace.html"
            self.assertEqual(compiled.run(timeline=path), expected)
            self.assertTrue(path.is_file())
            self.assertGreater(path.stat().st_size, 1000)

    def test_invalid_event_rejected_before_writing(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "trace.html"
            with self.assertRaises(ValueError):
                write_timeline(dict(seconds=1, trace=[dict(start=2, end=1)]), path)
            self.assertFalse(path.exists())
