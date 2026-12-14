// SPDX-License-Identifier: MIT
bool registerBinding()
{
    return RegisterHotKey(nullptr, 1, 0, 0) != 0;
}
