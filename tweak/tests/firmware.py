#!/usr/bin/env python3
"""Exercise the Sileo dependency and the install-time OS check without a phone."""
import io
import subprocess
import sys
import tarfile
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import build  # noqa: E402
import repo  # noqa: E402


def main():
    with tempfile.TemporaryDirectory() as folder:
        build.OUT = Path(folder)
        for architecture in build.JAILBREAKS:
            deb = build.package(architecture, {})
            depends = next(line for line in repo.control(deb).splitlines() if line.startswith('Depends: '))
            firmware = [dep for dep in depends.removeprefix('Depends: ').split(', ') if dep.startswith('firmware')]
            assert firmware == ['firmware (>= 16.0)'], (architecture, firmware)

            data = subprocess.check_output(['ar', '-p', deb, 'control.tar.xz'])
            with tarfile.open(fileobj=io.BytesIO(data)) as archive:
                script = archive.extractfile('./preinst').read().decode()
            # Shell functions take precedence over commands in the jailbreak's PATH.
            script = 'uname() { printf "%s\\n" "$RELEASE"; return "$STATUS"; }\n' + script
            cases = [('21.6.0', 0, 1), ('22.0.0', 0, 0), ('22.3.0', 0, 0), ('22.6.0', 0, 0),
                     ('23.0.0', 0, 1), ('', 0, 1), ('22.3.0', 1, 1)]
            for release, status, expected in cases:
                result = subprocess.run(['/bin/sh', '-c', script, 'preinst', 'install'],
                                        env={'RELEASE': release, 'STATUS': str(status)}, capture_output=True, text=True)
                assert result.returncode == expected, (architecture, release, status, result.stderr)
                if expected:
                    assert 'iOS 16' in result.stderr, result.stderr
                    assert (release if release and not status else 'Could not determine') in result.stderr, result.stderr
            print(architecture, 'firmware dependency and Darwin release checks passed')


if __name__ == '__main__':
    main()
