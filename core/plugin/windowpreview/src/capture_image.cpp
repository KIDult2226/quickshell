#include "capture_image.h"
#include <QQuickWindow>
#include <QSGSimpleTextureNode>

namespace {

class CaptureTextureNode final : public QSGSimpleTextureNode {
  public:
    quint64 imageRevision = 0;

    void replaceTexture(QSGTexture *texture)
    {
        QSGTexture *oldTexture = this->texture();
        if (oldTexture == texture)
            return;

        // Keep ownership explicit while swapping so the old render-thread
        // resource is destroyed before it can become stale.
        setOwnsTexture(false);
        setTexture(texture);
        delete oldTexture;
        setOwnsTexture(texture != nullptr);
    }
};
} // namespace

CaptureImage::CaptureImage(QQuickItem *parent) : QQuickItem(parent)
{
    setFlag(ItemHasContents);
}

void CaptureImage::updateImage(const QImage &image)
{
    if (m_image.cacheKey() == image.cacheKey())
        return;
    m_image = image;
    ++m_imageRevision;
    update();
}


void CaptureImage::setFrame(WindowPreviewFrame *frame)
{
    if (m_frame == frame)
        return;
    if (m_frame)
        disconnect(m_frame, nullptr, this, nullptr);
    setCapture(nullptr);
    m_frame = frame;
    updateImage(frame ? frame->image() : QImage());
    if (frame) {
        connect(frame, &WindowPreviewFrame::changed, this, [this] {
            updateImage(m_frame ? m_frame->image() : QImage());
        });
        connect(frame, &QObject::destroyed, this, [this] {
            updateImage(QImage());
            emit frameChanged();
        });
    }
    emit frameChanged();
}

void CaptureImage::setCapture(WindowCaptureProbe *capture)
{
    if (m_capture == capture)
        return;
    if (m_capture)
        disconnect(m_capture, nullptr, this, nullptr);
    if (capture && m_frame) {
        disconnect(m_frame, nullptr, this, nullptr);
        m_frame = nullptr;
        emit frameChanged();
    }
    m_capture = capture;
    updateImage(capture ? capture->image() : QImage());
    if (capture) {
        connect(capture, &WindowCaptureProbe::imageChanged, this, [this] {
            updateImage(m_capture ? m_capture->image() : QImage());
        });
        connect(capture, &QObject::destroyed, this, [this] {
            updateImage(QImage());
            emit captureChanged();
        });
    }
    emit captureChanged();
}

QSGNode *CaptureImage::updatePaintNode(QSGNode *oldNode, UpdatePaintNodeData *)
{
    // Scenegraph synchronization blocks the GUI thread; the owned image can
    // be read here without a mutex or another CPU-side copy.
    if (m_image.isNull() || !window()) {
        delete oldNode;
        return nullptr;
    }
    const QImage &image = m_image;
    const quint64 revision = m_imageRevision;

    auto *node = static_cast<CaptureTextureNode *>(oldNode);
    if (!node) {
        node = new CaptureTextureNode;
        node->setFiltering(QSGTexture::Linear);
    }

    if (node->imageRevision != revision || !node->texture()) {
        QSGTexture *texture = window()->createTextureFromImage(image);
        if (!texture) {
            delete node;
            return nullptr;
        }
        node->replaceTexture(texture);
        node->imageRevision = revision;
    }

    const QSize size = image.size().scaled(boundingRect().size().toSize(), Qt::KeepAspectRatio);
    node->setRect((width() - size.width()) / 2, (height() - size.height()) / 2, size.width(),
                  size.height());
    return node;
}
