#include "StereoImagerControlDialog.h"
#include "StereoImagerControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

StereoImagerControlDialog::StereoImagerControlDialog(StereoImagerControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Low Width"), this);
	knob_0->setModel(&controls->m_low_widthModel);
	knob_0->setHintText(tr("Low Width"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Mid Width"), this);
	knob_1->setModel(&controls->m_mid_widthModel);
	knob_1->setHintText(tr("Mid Width"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("High Width"), this);
	knob_2->setModel(&controls->m_high_widthModel);
	knob_2->setHintText(tr("High Width"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Mono Bass Hz"), this);
	knob_3->setModel(&controls->m_mono_bass_hzModel);
	knob_3->setHintText(tr("Mono Bass Hz"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Haas (ms)"), this);
	knob_4->setModel(&controls->m_haas_msModel);
	knob_4->setHintText(tr("Haas (ms)"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_5->setModel(&controls->m_mixModel);
	knob_5->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui
