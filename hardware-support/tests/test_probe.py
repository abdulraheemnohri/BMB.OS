import importlib.util, pathlib, unittest
MODULE=pathlib.Path(__file__).parents[1]/"probe.py"
spec=importlib.util.spec_from_file_location("bmbos_probe",MODULE)
probe=importlib.util.module_from_spec(spec); spec.loader.exec_module(probe)

class HardwareProbeTests(unittest.TestCase):
    def test_report_schema_and_sections(self):
        r=probe.build_report()
        self.assertEqual(r["schema"],1)
        for key in ("cpu","system_profile","pci_devices","gpu_devices","network_interfaces","accelerator_devices","backend_availability"):
            self.assertIn(key,r)
    def test_cpu_feature_list(self):
        self.assertIsInstance(probe.cpu_info()["features"],list)
    def test_network_interfaces_is_list(self):
        self.assertIsInstance(probe.network_interfaces(),list)
    def test_report_is_read_only_contract(self):
        r=probe.build_report()
        self.assertTrue(any("No drivers" in x for x in r["limitations"]))

if __name__=="__main__": unittest.main()
