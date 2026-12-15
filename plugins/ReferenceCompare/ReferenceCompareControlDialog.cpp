#include "ReferenceCompareControlDialog.h"
#include "ReferenceCompareControls.h"
#include "ReferenceCompare.h"
#include "Knob.h"
#include "LedCheckBox.h"

#include <QFileDialog>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

namespace lmms::gui
{

ReferenceCompareControlDialog::ReferenceCompareControlDialog(ReferenceCompareControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QVBoxLayout* layout = new QVBoxLayout(this);

	auto* listenLed = new LedCheckBox(tr("Listen to Reference"), this, tr("Listen to Reference"), LedCheckBox::LedColor::Green);
	listenLed->setModel(&controls->m_listen_refModel);

	auto* matchLed = new LedCheckBox(tr("Auto Match"), this, tr("Auto Match"), LedCheckBox::LedColor::Green);
	matchLed->setModel(&controls->m_auto_matchModel);

	auto* loopLed = new LedCheckBox(tr("Loop Reference"), this, tr("Loop Reference"), LedCheckBox::LedColor::Green);
	loopLed->setModel(&controls->m_loop_refModel);

	auto* trimKnob = new Knob(KnobType::Bright26, tr("Ref Trim (dB)"), this);
	trimKnob->setModel(&controls->m_ref_trimModel);
	trimKnob->setHintText(tr("Ref Trim (dB)"), "dB");

	auto* loadButton = new QPushButton(tr("Load Reference (.wav/.flac/.ogg)..."), this);
	QObject::connect(loadButton, &QPushButton::clicked, this, [this, controls]() {
		QString path = QFileDialog::getOpenFileName(this,
			tr("Select reference file"),
			"",
			tr("WAV files (*.wav);;FLAC files (*.flac);;OGG files (*.ogg)"));
		if (!path.isEmpty())
		{
			controls->m_effect->loadReferenceFile(path);
		}
	});

	layout->addWidget(listenLed);
	layout->addWidget(matchLed);
	layout->addWidget(loopLed);
	layout->addWidget(trimKnob);
	layout->addWidget(loadButton);
	layout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui
