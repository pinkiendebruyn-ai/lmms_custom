#include "AmpCabSimControlDialog.h"
#include "AmpCabSimControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

AmpCabSimControlDialog::AmpCabSimControlDialog(AmpCabSimControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Amp Mode"), this);
	knob_0->setModel(&controls->m_amp_modeModel);
	knob_0->setHintText(tr("Amp Mode"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Drive"), this);
	knob_1->setModel(&controls->m_driveModel);
	knob_1->setHintText(tr("Drive"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Bass (dB)"), this);
	knob_2->setModel(&controls->m_bass_dbModel);
	knob_2->setHintText(tr("Bass (dB)"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Mid (dB)"), this);
	knob_3->setModel(&controls->m_mid_dbModel);
	knob_3->setHintText(tr("Mid (dB)"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Treble (dB)"), this);
	knob_4->setModel(&controls->m_treble_dbModel);
	knob_4->setHintText(tr("Treble (dB)"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("Cab Type"), this);
	knob_5->setModel(&controls->m_cab_typeModel);
	knob_5->setHintText(tr("Cab Type"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	auto knob_6 = new Knob(KnobType::Bright26, tr("Out Gain (dB)"), this);
	knob_6->setModel(&controls->m_out_gain_dbModel);
	knob_6->setHintText(tr("Out Gain (dB)"), "%");
	gridLayout->addWidget(knob_6, 1, 2, Qt::AlignHCenter);
	auto knob_7 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_7->setModel(&controls->m_mixModel);
	knob_7->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_7, 1, 3, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui
