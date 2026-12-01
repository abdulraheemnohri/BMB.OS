import hashlib, importlib.util, json, pathlib, unittest
MODULE = pathlib.Path(__file__).parents[1] / "bmbos_update.py"
spec = importlib.util.spec_from_file_location("bmbos_update", MODULE)
u = importlib.util.module_from_spec(spec); spec.loader.exec_module(u)

class ManifestTests(unittest.TestCase):
    def valid(self):
        return {"schema": 1, "version": "1.2.3",
                "kernel": {"url": "https://example.org/kernel.elf",
                           "sha256": "a"*64, "size": 123}}
    def test_valid_manifest(self):
        self.assertEqual(u.parse_manifest(json.dumps(self.valid()).encode())["version"], "1.2.3")
    def test_reject_http(self):
        d=self.valid(); d["kernel"]["url"]="http://example.org/kernel"
        with self.assertRaises(u.UpdateError): u.parse_manifest(json.dumps(d).encode())
    def test_reject_bad_hash(self):
        d=self.valid(); d["kernel"]["sha256"]="xyz"
        with self.assertRaises(u.UpdateError): u.parse_manifest(json.dumps(d).encode())
    def test_reject_oversize(self):
        d=self.valid(); d["kernel"]["size"]=u.MAX_KERNEL+1
        with self.assertRaises(u.UpdateError): u.parse_manifest(json.dumps(d).encode())
    def test_reject_unknown_schema(self):
        d=self.valid(); d["schema"]=2
        with self.assertRaises(u.UpdateError): u.parse_manifest(json.dumps(d).encode())

class SlotTests(unittest.TestCase):
    def test_inactive_slot_a_to_b(self):
        import tempfile
        with tempfile.TemporaryDirectory() as d:
            root=pathlib.Path(d)
            state=root/"state.json"; state.write_text('{"stable_slot":"A"}')
            data={"version":"2.0.0"}
            target=u.install(data,b"kernel",root/"boot",state,root/"grub.d"/"41_bmbos",True)
            self.assertEqual(target,"B")
    def test_invalid_state_rejected(self):
        import tempfile
        with tempfile.TemporaryDirectory() as d:
            f=pathlib.Path(d)/"state.json"; f.write_text('{"stable_slot":"C"}')
            with self.assertRaises(u.UpdateError): u.load_state(f)

if __name__ == "__main__": unittest.main()
