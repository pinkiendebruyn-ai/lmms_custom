#include "MidSideEQControlDialog.h"
#include "MidSideEQControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

MidSideEQControlDialog::MidSideEQControlDialog(MidSideEQControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Routing Mode"), this);
	knob_0->setModel(&controls->m_routing_modeModel);
	knob_0->setHintText(tr("Routing Mode"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Low Cut (Hz)"), this);
	knob_1->setModel(&controls->m_low_cut_hzModel);
	knob_1->setHintText(tr("Low Cut (Hz)"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Low Shelf (dB)"), this);
	knob_2->setModel(&controls->m_low_shelf_dbModel);
	knob_2->setHintText(tr("Low Shelf (dB)"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Low Mid (dB)"), this);
	knob_3->setModel(&controls->m_low_mid_dbModel);
	knob_3->setHintText(tr("Low Mid (dB)"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("High Mid (dB)"), this);
	knob_4->setModel(&controls->m_high_mid_dbModel);
	knob_4->setHintText(tr("High Mid (dB)"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("High Shelf (dB)"), this);
	knob_5->setModel(&controls->m_high_shelf_dbModel);
	knob_5->setHintText(tr("High Shelf (dB)"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	auto knob_6 = new Knob(KnobType::Bright26, tr("High Cut (Hz)"), this);
	knob_6->setModel(&controls->m_high_cut_hzModel);
	knob_6->setHintText(tr("High Cut (Hz)"), "%");
	gridLayout->addWidget(knob_6, 1, 2, Qt::AlignHCenter);
	auto knob_7 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_7->setModel(&controls->m_mixModel);
	knob_7->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_7, 1, 3, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui
