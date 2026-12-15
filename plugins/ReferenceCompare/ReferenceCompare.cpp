#include "ReferenceCompare.h"

#include "embed.h"
#include "plugin_export.h"

#include <QFile>
#include <sndfile.h>
#include <cstring>

namespace lmms
{

extern "C"
{

Plugin::Descriptor PLUGIN_EXPORT referencecompare_plugin_descriptor =
{
	LMMS_STRINGIFY(PLUGIN_NAME),
	"ReferenceCompare",
	QT_TRANSLATE_NOOP("PluginBrowser", "Compares the input against a loaded reference audio file."),
	"LMMS Developers",
	0x0100,
	Plugin::Type::Effect,
	new PixmapLoader("lmms-plugin-logo"),
	nullptr,
	nullptr,
};

}


ReferenceCompare::ReferenceCompare(Model* parent, const Descriptor::SubPluginFeatures::Key* key) :
	Effect(&referencecompare_plugin_descriptor, parent, key),
	m_controls(this)
{
	m_refPos = 0;
}

Effect::ProcessStatus ReferenceCompare::processImpl(SampleFrame* buf, const f_cnt_t frames)
{
	if (m_refAudio.empty() || !m_controls.m_listen_refModel.value())
	{
		return Effect::ProcessStatus::Continue;
	}

	// Output the reference audio. The read index wraps around.
	const f_cnt_t refFrames = static_cast<f_cnt_t>(m_refAudio.size() / 2);
	if (refFrames <= 0)
	{
		return Effect::ProcessStatus::Continue;
	}
	for (f_cnt_t i = 0; i < frames; ++i)
	{
		f_cnt_t idx = m_refPos % refFrames;
		buf[i][0] = m_refAudio[idx * 2];
		buf[i][1] = m_refAudio[idx * 2 + 1];
		m_refPos = (m_refPos + 1) % refFrames;
	}
	return Effect::ProcessStatus::Continue;
}

bool ReferenceCompare::loadReferenceFile(const QString& path)
{
	QFile file(path);
	if (!file.open(QIODevice::ReadOnly))
	{
		return false;
	}
	SF_INFO info;
	std::memset(&info, 0, sizeof(info));
	SNDFILE* sndfile = sf_open(path.toUtf8().constData(), SFM_READ, &info);
	if (sndfile == nullptr)
	{
		return false;
	}
	const int frames = info.frames > 0 ? info.frames : 0;
	const int channels = info.channels > 0 ? info.channels : 1;
	std::vector<float> buffer(static_cast<std::size_t>(frames) * channels);
	if (frames > 0)
	{
		sf_count_t read = sf_read_float(sndfile, buffer.data(), frames);
		if (read < 0) { sf_close(sndfile); return false; }
	}
	sf_close(sndfile);
	m_refAudio = std::move(buffer);
	m_refFilePath = path;
	return true;
}

void ReferenceCompare::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	Effect::saveSettings(doc, _this);
	_this.setAttribute("ref_file_path", m_refFilePath);
}

void ReferenceCompare::loadSettings(const QDomElement& _this)
{
	Effect::loadSettings(_this);
	m_refFilePath = _this.attribute("ref_file_path");
}

} // namespace lmms
