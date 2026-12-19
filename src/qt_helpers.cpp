#include "qt_helpers.h"

#include "window_gui.h"
#include "strings_func.h"
#include "string_func.h"

#include "table/strings.h"
#include "table/sprites.h"

#include <QWidget>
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
	if (dt.data.string != STR_NULL) {
		QString str = stringForQt(GetString(dt.data.string));

		if (
			w->inherits("QLabel") ||
			w->inherits("QPushButton")
		) {
			w->setProperty("text", str);
		}
	}

	if (dt.tooltip != STR_NULL)
		w->setToolTip(stringForQt(GetString(dt.tooltip)));
}

QWidget *findAncestorQtWindow(QWidget *widget)
{
	QWidget *current = widget;

	for (; current->parentWidget() != nullptr; current = current->parentWidget())
		if (current->property("ttdWindow").isValid())
			return current;

	return current;
}

Window *findAncestorTTDWindow(QWidget *widget)
{
	if (QWidget *window = findAncestorQtWindow(widget); window->property("ttdWindow").isValid())
		return window->property("ttdWindow").value<Window *>();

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
