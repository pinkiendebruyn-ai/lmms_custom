#ifndef LMMS_SAMPLE_ANALYZER_H
#define LMMS_SAMPLE_ANALYZER_H

#include <array>
#include <QString>
#include <QStringList>

namespace lmms
{

struct SampleAnalysisResult
{
	bool valid = false;
	float durationSec = 0.0f;
	float detectedBpm = 0.0f;
	QString detectedKey;
	std::array<float, 64> waveformPeaks{};
	float crestFactor = 0.0f;
	float subToMidRatio = 0.0f;
	float spectralCentroid = 0.0f;
	float envelopeDecay = 0.0f;
};

class SampleAnalyzer
{
public:
	static SampleAnalysisResult analyzeFile(const QString& filePath);
	static QString findBestMatchingSample(const QString& role, const QString& genre, const QStringList& searchDirs);
};

} // namespace lmms

#endif
