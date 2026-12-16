#include "WaveCandyControls.h"
#include "WaveCandy.h"

namespace lmms
{

WaveCandyControls::WaveCandyControls(WaveCandy* effect) :
	EffectControls(effect),
	m_effect(effect),
	m_display_modeModel(0, 0, 3, this, tr("Display Mode")),
	m_color_themeModel(0, 0, 2, this, tr("Color Theme")),
	m_zoomModel(1.0, 0.5, 4.0, 0.01, this, tr("Zoom")),
	m_freezeModel(false, this, tr("Freeze"))
{
}

void WaveCandyControls::saveSettings(QDomDocument& doc, QDomElement& _this)
{
	m_display_modeModel.saveSettings(doc, _this, "display_mode");
	m_color_themeModel.saveSettings(doc, _this, "color_theme");
	m_zoomModel.saveSettings(doc, _this, "zoom");
	m_freezeModel.saveSettings(doc, _this, "freeze");
	const std::array<float, 2048>& ring = m_effect->ringBuffer();
	for (int i = 0; i < static_cast<int>(ring.size()); ++i)
	{
		_this.setAttribute(QString("ring_") + QString::number(i),
			QString::number(static_cast<double>(ring[i]), 'g', 17));
	}
}

void WaveCandyControls::loadSettings(const QDomElement& _this)
{
	m_display_modeModel.loadSettings(_this, "display_mode");
	m_color_themeModel.loadSettings(_this, "color_theme");
	m_zoomModel.loadSettings(_this, "zoom");
	m_freezeModel.loadSettings(_this, "freeze");
	std::array<float, 2048> ring{};
	for (int i = 0; i < static_cast<int>(ring.size()); ++i)
	{
		const QString value = _this.attribute(QString("ring_") + QString::number(i));
		if (!value.isEmpty())
		{
			ring[i] = static_cast<float>(value.toDouble());
		}
	}
	m_effect->setRing(ring);
}

} // namespace lmms
