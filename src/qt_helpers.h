#ifndef QT_HELPERS_H
#define QT_HELPERS_H

#include "widget_type.h"
#include <QLabel>

QString stringForQt(std::string ttdString);
void applyDataTipToQWidget(const NWidgetPartDataTip& dt, QWidget *w);

QWidget	*findAncestorQtWindow(QWidget *widget);
Window	*findAncestorTTDWindow(QWidget *widget);

class PhantomWindowTitle : public QLabel	/// In TTD, the window title is its own widget, and making it its own widget in Qt makes the implementation easier. This widget hides itself upon QEvent::Polish
{
	Q_OBJECT
public:
	PhantomWindowTitle(QWidget *parent = nullptr);
};

class TTDProxyWindow : public QWidget
{
	Q_OBJECT

	Window *m_ttdWin;

public:
	TTDProxyWindow(Window *ttdWin, QWidget *parent = nullptr) : QWidget(parent), m_ttdWin(ttdWin) {}

	inline Window *ttdWindow() { return m_ttdWin; }

Q_SIGNALS:
	void dataInvalidated();
};

#endif // QT_HELPERS_H
