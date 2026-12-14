// SPDX-License-Identifier: MIT
void publish(QMimeData *data)
{
    QClipboard *target = QGuiApplication::clipboard();
    QGuiApplication::clipboard()->setMimeData(data);
}
