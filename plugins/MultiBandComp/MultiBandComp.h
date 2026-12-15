#ifndef LMMS_MultiBandComp_H
#define LMMS_MultiBandComp_H

#include "Effect.h"
#include "MultiBandCompControls.h"

namespace lmms
{

class MultiBandCompEffect : public Effect
{
public:
	MultiBandCompEffect(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~MultiBandCompEffect() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

private:
	MultiBandCompControls m_controls;

	friend class MultiBandCompControls;
};

} // namespace lmms

#endif // LMMS_MultiBandComp_H
