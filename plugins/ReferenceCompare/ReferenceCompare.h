#ifndef LMMS_REFERENCECOMPARE_H
#define LMMS_REFERENCECOMPARE_H

#include "Effect.h"
#include "ReferenceCompareControls.h"

#include <vector>

namespace lmms
{

class ReferenceCompare : public Effect
{
public:
	ReferenceCompare(Model* parent, const Descriptor::SubPluginFeatures::Key* key);
	~ReferenceCompare() override = default;

	ProcessStatus processImpl(SampleFrame* buf, const f_cnt_t frames) override;

	EffectControls* controls() override
	{
		return &m_controls;
	}

	bool loadReferenceFile(const QString& path);

	void saveSettings(QDomDocument& doc, QDomElement& parent) override;
	void loadSettings(const QDomElement& parent) override;

	const std::vector<float>& referenceAudio() const { return m_refAudio; }
	const QString& referenceFilePath() const { return m_refFilePath; }

private:
	ReferenceCompareControls m_controls;
	std::vector<float> m_refAudio;
	QString m_refFilePath;
	f_cnt_t m_refPos = 0;
};

} // namespace lmms

#endif // LMMS_REFERENCECOMPARE_H
