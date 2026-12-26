#!/usr/bin/env python3
"""Build and link-test the opt-in SwiftUI backports for arm64 iOS 17+ clients."""
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
VIEWS = ROOT / 'shims/subviews'
OUT = ROOT / 'build/views17'


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    swift = ['xcrun', '--sdk', 'iphoneos', 'swiftc', '-target', 'arm64-apple-ios17.0', '-parse-as-library']
    with tempfile.TemporaryDirectory(dir=OUT) as folder:
        work = Path(folder)
        library = work / 'libEncoreViews17.a'
        module = work / 'EncoreViews17.swiftmodule'
        subprocess.run([*swift, '-D', 'ENCORE_VIEWS17', '-module-name', 'EncoreViews17', '-O',
                        '-emit-library', '-static', '-emit-module', '-emit-module-path', module,
                        VIEWS / 'SubviewCollections.swift', VIEWS / 'Sections.swift', VIEWS / 'ScrollGeometry.swift',
                        '-o', library], check=True)
        subprocess.run([*swift, '-I', work, ROOT / 'tests/mobile/Views17Client.swift', library,
                        '-o', work / 'client'], check=True)
        for file in (library, module):
            file.replace(OUT / file.name)
    print('Linked the iOS 17 client with', OUT / library.name)


if __name__ == '__main__':
    main()
