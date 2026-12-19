#include "qt_helpers.h"

#include "window_gui.h"
#include "strings_func.h"
#include "string_func.h"
#include "gfx_func.h"

#include "table/strings.h"
#include "table/sprites.h"

#include <QWidget>
#include <QPushButton>
#include "objecteventlistener.h"

QString stringForQt(std::string ttdString)
{
	return QString::fromStdString(
		StrMakeValid(ttdString)
	)
	.replace("?", "")
	.replace("&", "&&");
}

void applyDataTipToQWidget(const NWidgetPartDataTip &dt, QWidget *w)
{
	if (dt.tooltip != STR_NULL)
		w->setToolTip(stringForQt(GetString(dt.tooltip)));

	if (dt.data.string != STR_NULL) {
		QString str = stringForQt(GetString(dt.data.string));

		if (
			// w->inherits("QLabel") ||
			w->inherits("PhantomWindowTitle")
		) {
			w->setProperty("text", str);
		}
	}

	if (dt.data.sprite != 0) {
		if (auto *but = qobject_cast<QPushButton *>(w)) {
			std::unique_ptr<uint32_t[]> buffer = DrawSpriteToRgbaBuffer(dt.data.sprite, ZoomLevel::Normal);
			Dimension size = GetSpriteSize(dt.data.sprite, nullptr, ZoomLevel::Normal);

			uint32_t* rawPtr = buffer.release();

			auto img = QImage(
				reinterpret_cast<uchar*>(rawPtr),
				size.width,
				size.height,
				QImage::Format_ARGB32,
				[](void* info) {
					delete[] static_cast<uint32_t*>(info);
				},
				rawPtr // Passed to 'info' in the cleanup callback
			);

			but->setIcon(QIcon(QPixmap::fromImage(img)));
			but->setIconSize(QSize(size.width, size.height));
		}
	}
}

QWidget *findAncestorQtWindow(QWidget *widget)
{
	QWidget *current = widget;

	for (; current->parentWidget() != nullptr; current = current->parentWidget())
		if (qobject_cast<TTDProxyWindow *>(current))
			return current;

	return current;
}

Window *findAncestorTTDWindow(QWidget *widget)
{
	if (auto *window = qobject_cast<TTDProxyWindow *>(findAncestorQtWindow(widget)))
		return window->ttdWindow();

	return nullptr;
}

PhantomWindowTitle::PhantomWindowTitle(QWidget *parent) : QLabel(parent) {
	setText("Title");

	onEvent(this, QEvent::Polish, [=](QEvent *) {
		if (auto *win = findAncestorQtWindow(this))
			win->setWindowTitle(this->text());
		this->setVisible(false);
	});
}
