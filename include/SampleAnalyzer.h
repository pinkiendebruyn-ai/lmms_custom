#ifndef LMMS_SAMPLE_ANALYZER_H
#define LMMS_SAMPLE_ANALYZER_H

#include <array>
#include <QString>

namespace lmms
{

struct SampleAnalysisResult
{
	bool valid = false;
	float durationSec = 0.0f;
	float detectedBpm = 0.0f;
	QString detectedKey;
	std::array<float, 64> waveformPeaks{};
};

class SampleAnalyzer
{
public:
	static SampleAnalysisResult analyzeFile(const QString& filePath);
};

} // namespace lmms

#endif
