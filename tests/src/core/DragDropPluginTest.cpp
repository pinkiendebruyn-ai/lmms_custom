/*
 * DragDropPluginTest.cpp - verify that plugins can be instantiated via the
 * drag-and-drop path (keyFromDnd = true) for the new instrument plugins.
 */

#include <QtTest>

#include "PluginFactory.h"
#include "Engine.h"
#include "Plugin.h"
#include "Instrument.h"

class DragDropPluginTest : public QObject
{
	Q_OBJECT
private slots:
	void testNewInstrumentPluginViaDnDPath()
	{
		using namespace lmms;

		PluginFactory* pf = getPluginFactory();
		QVERIFY(pf != nullptr);
		pf->setupSearchPaths();
		pf->discoverPlugins();

		// Find the descriptor for "polyfm"
		const Plugin::Descriptor* desc = nullptr;
		const Plugin::DescriptorList descs = pf->descriptors();
		for (const Plugin::Descriptor* d : descs)
		{
			if (QString(d->name) == "polyfm")
			{
				desc = d;
				break;
			}
		}
		QVERIFY(desc != nullptr);

		// Build the DnD key the way PluginBrowser does
		Plugin::Descriptor::SubPluginFeatures::Key key(desc, desc->name);
		Engine::setDndPluginKey(&key);

		// Emulate dropping the plugin onto an instrument track
		Instrument* inst = Instrument::instantiate(QString("polyfm"), nullptr, nullptr, true);
		QVERIFY(inst != nullptr);
		QVERIFY(dynamic_cast<Instrument*>(inst) != nullptr);
		QVERIFY(inst->descriptor() != nullptr);
		QCOMPARE(QString(inst->descriptor()->name), QString("polyfm"));
	}
};

QTEST_GUILESS_MAIN(DragDropPluginTest)
#include "DragDropPluginTest.moc"
