#include "WaveCandyControlDialog.h"
#include "WaveCandyControls.h"
#include "WaveCandy.h"
#include "Knob.h"
#include "LedCheckBox.h"

#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>
#include <QPainter>
#include <QPaintEvent>
#include <array>
#include <cmath>
#include <algorithm>

namespace lmms::gui
{

class WaveCandyCanvas : public QWidget
{
public:
	WaveCandyCanvas(QWidget* parent, const std::array<float, 2048>& ring,
		IntModel* displayMode, IntModel* colorTheme, FloatModel* zoom, BoolModel* freeze)
		: QWidget(parent),
		m_ring(ring),
		m_displayMode(displayMode),
		m_colorTheme(colorTheme),
		m_zoom(zoom),
		m_freeze(freeze)
	{
	}

protected:
	void paintEvent(QPaintEvent* event) override
	{
		QPainter painter(this);
	 painter.setRenderHint(QPainter::Antialiasing);

		int w = width();
		int h = height();
		if (w <= 0 || h <= 0) { return; }

		bool freeze = m_freeze ? m_freeze->value() : false;
		float zoom = m_zoom ? m_zoom->value() : 1.0f;
		if (freeze) { zoom = 1.0f; }
		int theme = m_colorTheme ? m_colorTheme->value() : 0;

		QColor base(18, 20, 28);
		if (!freeze)
		{
			if (theme == 0) { base = QColor(16, 24, 40); }
			else if (theme == 1) { base = QColor(30, 34, 44); }
			else { base = QColor(44, 36, 22); }
		}
		painter.fillRect(0, 0, w, h, base);

		int mode = m_displayMode ? m_displayMode->value() : 0;

		switch (mode)
		{
		case 0:
			for (int k = 0; k < w; ++k)
			{
				double t = 2.0 * M_PI * (k * 0.01);
				double x = std::cos(3.0 * t) * (w * 0.5) * zoom;
				double y = std::sin(2.0 * t) * (h * 0.5) * zoom;
				painter.setPen(QPen(QColor(0, 220, 255), 1));
				painter.drawPoint(static_cast<int>(x), static_cast<int>(h - 1 - y));
			}
			break;
		case 1:
		{
			int n = qMin<int>(w, int(m_ring.size()));
			painter.setPen(QPen(QColor(0, 200, 187), 1));
			for (int i = 0; i < n; ++i)
			{
				double y = (m_ring[i] - 1.0) * 0.5 * h;
				painter.drawPoint(i, h - 1 - static_cast<int>(y));
			}
			break;
		}
		case 2:
		{
			int bands = 32;
			int bw = w / bands;
			painter.setPen(QPen(QColor(0, 180, 120), 1));
			for (int b = 0; b < bands; ++b)
			{
				float max = 0.0f;
				for (int i = b * bw; i < (b + 1) * bw && i < int(m_ring.size()); ++i)
				{
					float v = static_cast<float>(std::fabs(m_ring[i]));
					if (v > max) { max = v; }
				}
				int bh = static_cast<int>(max * h * zoom);
				painter.drawRect(b * bw, h - bh, bw, bh);
			}
			break;
		}
		default:
		{
			int n = qMin<int>(w, int(m_ring.size()));
			int bars = qMax(1, n / 16);
			int bw = w / bars;
			for (int b = 0; b < bars; ++b)
			{
				float sum = 0.0f;
				int cnt = 0;
				for (int i = b * 16; i < (b + 1) * 16 && i < n; ++i)
				{
					sum += m_ring[i] * m_ring[i];
					++cnt;
				}
				float rms = cnt > 0 ? std::sqrt(sum / cnt) : 0.0f;
				int bh = static_cast<int>(rms * h * zoom);
				painter.setPen(QPen(QColor(0, 200, 220), 1));
				painter.drawRect(b * bw, h - bh, bw, bh);
			}
			break;
		}
		}
	}

private:
	const std::array<float, 2048>& m_ring;
	IntModel* m_displayMode;
	IntModel* m_colorTheme;
	FloatModel* m_zoom;
	BoolModel* m_freeze;
};

WaveCandyControlDialog::WaveCandyControlDialog(WaveCandyControls* controls) :
	EffectControlDialog(controls)
{
	setAutoFillBackground(true);
	QVBoxLayout* layout = new QVBoxLayout(this);

	auto* canvas = new WaveCandyCanvas(this, controls->m_effect->ringBuffer(),
		&controls->m_display_modeModel, &controls->m_color_themeModel,
		&controls->m_zoomModel, &controls->m_freezeModel);

	auto* timer = new QTimer(this);
	timer->setInterval(33);
	QObject::connect(timer, &QTimer::timeout, canvas, [canvas]() { canvas->update(); });

	// knobs for the display mode, color theme, zoom, and freeze
	auto* modeKnob = new Knob(KnobType::Bright26, tr("Display Mode"), this);
	modeKnob->setModel(&controls->m_display_modeModel);
	modeKnob->setHintText(tr("Display Mode"), "#");
	auto* themeKnob = new Knob(KnobType::Bright26, tr("Color Theme"), this);
	themeKnob->setModel(&controls->m_color_themeModel);
	themeKnob->setHintText(tr("Color Theme"), "#");
	auto* zoomKnob = new Knob(KnobType::Bright26, tr("Zoom"), this);
	zoomKnob->setModel(&controls->m_zoomModel);
	zoomKnob->setHintText(tr("Zoom"), "x");
	auto* freezeLed = new LedCheckBox(tr("Freeze"), this, tr("Freeze"), LedCheckBox::LedColor::Green);
	freezeLed->setModel(&controls->m_freezeModel);

	layout->addWidget(canvas);
	layout->addWidget(modeKnob);
	layout->addWidget(themeKnob);
	layout->addWidget(zoomKnob);
	layout->addWidget(freezeLed);
	layout->setSizeConstraint(QLayout::SetFixedSize);
}

} // namespace lmms::gui
