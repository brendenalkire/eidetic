// SPDX-License-Identifier: MIT
void copy(const QImage &image)
{
    QGuiApplication::clipboard()->setImage(image);
}
