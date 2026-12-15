#include "StudioNotebookControlDialog.h"
#include "StudioNotebookControls.h"
#include "embed.h"
#include "Knob.h"
#include "LedCheckBox.h"

#include <QScrollBar>
#include <QTabWidget>
#include <QTextEdit>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

#include "Engine.h"
#include "Song.h"

namespace lmms::gui
{

StudioNotebookControlDialog::StudioNotebookControlDialog(StudioNotebookControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QVBoxLayout* layout = new QVBoxLayout(this);

	auto* tabWidget = new QTabWidget(this);
	tabWidget->setObjectName("notebookTabs");
	const QStringList tabTitles = { tr("Lyrics / Cues"), tr("Mix Notes"), tr("Mastering"), tr("Links & Patch Notes") };
	QTextEdit* tabEdits[4] = { nullptr, nullptr, nullptr, nullptr };
	for (int i = 0; i < 4; ++i)
	{
		auto* page = new QWidget(tabWidget);
		auto* edit = new QTextEdit(page);
		edit->setObjectName(QString("notebookTab%1").arg(i));
		edit->setPlainText(controls->m_tabHtml[i]);
		QObject::connect(edit, &QTextEdit::textChanged,
			[controls, i, edit]() { controls->m_tabHtml[i] = edit->toPlainText(); });
		tabWidget->addTab(page, tabTitles[i]);
		tabEdits[i] = edit;
	}
	QObject::connect(tabWidget, &QTabWidget::currentChanged,
		[controls](int index) { controls->m_active_tabModel.setValue(index); });

	auto* led = new LedCheckBox(tr("Auto Scroll"), this, tr("Auto Scroll"), LedCheckBox::LedColor::Green);
	led->setModel(&controls->m_auto_scrollModel);

	auto* knob = new Knob(KnobType::Bright26, tr("Active Tab"), this);
	knob->setModel(&controls->m_active_tabModel);
	knob->setHintText(tr("Active Tab"), "#");

	auto* scrollTimer = new QTimer(this);
	scrollTimer->setInterval(500);
	QObject::connect(scrollTimer, &QTimer::timeout, this, [this, tabWidget]() {
		Song* song = Engine::getSong();
		if (song && song->isPlaying())
		{
			QWidget* page = tabWidget->currentWidget();
			if (page)
			{
				QTextEdit* edit = page->findChild<QTextEdit*>();
				if (edit)
				{
					edit->verticalScrollBar()->setValue(edit->verticalScrollBar()->maximum());
				}
			}
		}
	});

	layout->addWidget(tabWidget);
	layout->addWidget(led);
	layout->addWidget(knob);
	layout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui
