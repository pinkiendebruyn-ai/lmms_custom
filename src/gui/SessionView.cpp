#include "SessionView.h"

#include <QVBoxLayout>
#include <QLabel>

namespace lmms::gui
{
SessionView::SessionView(QWidget* parent) : QWidget(parent)
{
	auto l = new QVBoxLayout(this);
	l->addWidget(new QLabel("Session View", this));
}
}
