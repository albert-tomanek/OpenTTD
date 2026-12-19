#include "qt_helpers.h"

#include "strings_func.h"
#include "string_func.h"

#include "table/strings.h"
#include "table/sprites.h"

#include <QWidget>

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
		if (
				w->inherits("QLabel") ||
				w->inherits("QPushButton")
				) {

			w->setProperty("text", stringForQt(GetString(dt.data.string)));
		}
	}

	if (dt.tooltip != STR_NULL)
		w->setToolTip(stringForQt(GetString(dt.tooltip)));
}
