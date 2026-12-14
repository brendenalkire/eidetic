# Third-party notices

Eidetic is licensed under the MIT License (see `LICENSE`). This file lists the
third-party software that Eidetic uses and the repository files derived from
third-party files.

## Qt

- Component: Qt 6.12.1, by The Qt Company Ltd. and other contributors.
- Modules used by the application: Qt Core, Qt Gui, Qt Sql, and Qt Widgets.
- Module used by the tests only, and not distributed with the application: Qt
  Test.
- License: GNU Lesser General Public License version 3 (LGPLv3),
  `https://www.gnu.org/licenses/lgpl-3.0.html`.
- Linking: Eidetic links Qt dynamically. The Qt modules are separate dynamic
  link library (DLL) files, which a user may replace with a modified build of
  the same Qt version. Eidetic does not modify Qt.
- Source code: the complete corresponding source code of Qt 6.12.1 is available
  at `https://download.qt.io/official_releases/qt/6.12/6.12.1/`.
- Components bundled within Qt: Qt itself contains third-party components under
  their own licenses. The page "Licenses used in Qt"
  (`https://doc.qt.io/qt-6/licenses-used-in-qt.html`) lists them by Qt module.
  The release tranche (Tranche 19) completes this list against the Qt DLLs that
  a release ships.

## Repository files derived from third-party files

### .clang-format

The file `.clang-format` is derived from the Qt file `_clang-format` in the
repository `qt/qt5` at tag `v6.12.1`. The only change is the line
`Standard: c++17`, which reads `Standard: c++20`. The file keeps its original
header.

- License: BSD-3-Clause.
- Copyright: `Copyright (C) 2016 Olivier Goffart <ogoffart@woboq.com>`.

License text, as distributed by Qt in `LICENSES/BSD-3-Clause.txt`:

```text
Copyright (C) 2016 Olivier Goffart <ogoffart@woboq.com>

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice, this
   list of conditions and the following disclaimer.
2. Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.
3. Neither the name of the copyright holder nor the names of its contributors
   may be used to endorse or promote products derived from this software
   without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
(INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```
