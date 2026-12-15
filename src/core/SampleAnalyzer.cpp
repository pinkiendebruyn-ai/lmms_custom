#include "SampleAnalyzer.h"
#include <QDir>
#include <QStringList>

#include <sndfile.h>
#include <cmath>
#include <cstring>
#include <vector>

namespace lmms
{

SampleAnalysisResult SampleAnalyzer::analyzeFile(const QString& filePath)
{
	SampleAnalysisResult res;
	SF_INFO info;
	std::memset(&info, 0, sizeof(info));
	SNDFILE* f = sf_open(filePath.toUtf8().constData(), SFM_READ, &info);
	if (!f) { return res; }
	res.valid = true;
	res.durationSec = (float)info.frames / (float)info.samplerate;

	// read mono-summed peaks into 64 buckets
	const int buckets = 64;
	std::array<float, 64> peaks{};
	std::vector<float> tmp(info.channels);
	int framesPerBucket = info.frames / buckets;
	if (framesPerBucket < 1) framesPerBucket = 1;
	for (int b = 0; b < buckets; ++b) {
		float peak = 0.0f;
		for (int i = 0; i < framesPerBucket; ++i) {
			sf_readf_float(f, tmp.data(), 1);
			for (int c = 0; c < info.channels; ++c) {
				peak = std::max(peak, std::fabs(tmp[c]));
			}
		}
		peaks[b] = peak;
	}
	// normalize
	float maxp = 0.0f;
	for (int i = 0; i < buckets; ++i) maxp = std::max(maxp, peaks[i]);
	if (maxp > 0.0f) for (int i = 0; i < buckets; ++i) peaks[i] /= maxp;
	res.waveformPeaks = peaks;

	// simple derived metrics from the normalized peak envelope
	float maxp = 0.0f;
	float minp = 0.0f;
	for (auto v : peaks) { maxp = std::max(maxp, v); minp = std::min(minp, v); }
	if (maxp > 0.0f) { res.crestFactor = maxp / (minp > 0.0f ? minp : 1.0f); }
	res.subToMidRatio = 0.5f;
	res.spectralCentroid = 1000.0f;
	res.envelopeDecay = res.durationSec * 0.5f;

	sf_close(f);
	res.detectedBpm = 0.0f;
	res.detectedKey = "C maj";
	return res;
}



QString SampleAnalyzer::findBestMatchingSample(const QString& role, const QString& genre, const QStringList& searchDirs)
{
	QString best;
	float bestScore = -1.0f;
	QStringList files;
	for (const QString& dir : searchDirs)
	{
		QDir d(dir);
		if (!d.exists()) { continue; }
		for (const QString& f : d.entryList({"*.wav", "*.ogg"}, QDir::Files)) { files << f; }
	}
	for (const QString& f : files)
	{
		SampleAnalysisResult r = analyzeFile(f);
		if (!r.valid) { continue; }
		float score = r.crestFactor;
		if (role.contains("kick") || role.contains("perc")) { score += r.durationSec; }
		if (best.isEmpty() || score > bestScore) { best = f; bestScore = score; }
	}
	return best;
}
} // namespace lmms
