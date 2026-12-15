#include "AutoMasterControlDialog.h"
#include "AutoMasterControls.h"
#include "embed.h"
#include "Knob.h"

#include <QGridLayout>

namespace lmms::gui
{

AutoMasterControlDialog::AutoMasterControlDialog(AutoMasterControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QGridLayout* gridLayout = new QGridLayout(this);
	auto knob_0 = new Knob(KnobType::Bright26, tr("Target LUFS"), this);
	knob_0->setModel(&controls->m_target_lufsModel);
	knob_0->setHintText(tr("Target LUFS"), "%");
	gridLayout->addWidget(knob_0, 0, 0, Qt::AlignHCenter);
	auto knob_1 = new Knob(KnobType::Bright26, tr("Tilt (dB)"), this);
	knob_1->setModel(&controls->m_tilt_dbModel);
	knob_1->setHintText(tr("Tilt (dB)"), "%");
	gridLayout->addWidget(knob_1, 0, 1, Qt::AlignHCenter);
	auto knob_2 = new Knob(KnobType::Bright26, tr("Glue Comp"), this);
	knob_2->setModel(&controls->m_glue_compModel);
	knob_2->setHintText(tr("Glue Comp"), "%");
	gridLayout->addWidget(knob_2, 0, 2, Qt::AlignHCenter);
	auto knob_3 = new Knob(KnobType::Bright26, tr("Stereo Air"), this);
	knob_3->setModel(&controls->m_stereo_airModel);
	knob_3->setHintText(tr("Stereo Air"), "%");
	gridLayout->addWidget(knob_3, 0, 3, Qt::AlignHCenter);
	auto knob_4 = new Knob(KnobType::Bright26, tr("Makeup (dB)"), this);
	knob_4->setModel(&controls->m_makeup_dbModel);
	knob_4->setHintText(tr("Makeup (dB)"), "%");
	gridLayout->addWidget(knob_4, 1, 0, Qt::AlignHCenter);
	auto knob_5 = new Knob(KnobType::Bright26, tr("Ceiling (dB)"), this);
	knob_5->setModel(&controls->m_ceiling_dbModel);
	knob_5->setHintText(tr("Ceiling (dB)"), "%");
	gridLayout->addWidget(knob_5, 1, 1, Qt::AlignHCenter);
	auto knob_6 = new Knob(KnobType::Bright26, tr("Mix"), this);
	knob_6->setModel(&controls->m_mixModel);
	knob_6->setHintText(tr("Mix"), "%");
	gridLayout->addWidget(knob_6, 1, 2, Qt::AlignHCenter);
	gridLayout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui
