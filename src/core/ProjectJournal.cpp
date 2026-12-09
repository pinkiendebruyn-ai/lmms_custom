/*
 * ProjectJournal.cpp - implementation of ProjectJournal
 *
 * Copyright (c) 2006-2014 Tobias Doerffel <tobydox/at/users.sourceforge.net>
 *
 * This file is part of LMMS - https://lmms.io
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this program (see COPYING); if not, write to the
 * Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301 USA.
 *
 */

#include <cstdlib>
#include <QDomElement>

#include "ProjectJournal.h"
#include "ConfigManager.h"
#include "Engine.h"
#include "JournallingObject.h"
#include "lmms_math.h"
#include "Song.h"
#include "AutomationClip.h"

namespace lmms
{

//! Avoid clashes between loaded IDs (have the bit cleared)
//! and newly created IDs (have the bit set)
static const int EO_ID_MSB = 1 << 23;

ProjectJournal::ProjectJournal() :
	m_joIDs(),
	m_undoCheckPoints(),
	m_redoCheckPoints(),
	m_journalling( false )
{
}




void ProjectJournal::undo()
{
	while( !m_undoCheckPoints.isEmpty() )
	{
		CheckPoint c = m_undoCheckPoints.pop();
		CheckPoint redoBatch;
		bool restoredAny = false;

		for (const auto& entry : c.m_objects)
		{
			JournallingObject *jo = m_joIDs[entry.first];

			if( jo )
			{
				DataFile curState( DataFile::Type::JournalData );
				jo->saveState( curState, curState.content() );
				redoBatch.add(entry.first, curState);

				bool prev = isJournalling();
				setJournalling( false );
				jo->restoreState( entry.second.content().firstChildElement() );
				setJournalling( prev );
				restoredAny = true;

				// loading AutomationClip connections correctly
				if (!entry.second.content().elementsByTagName("automationclip").isEmpty())
				{
					AutomationClip::resolveAllIDs();
				}
			}
		}

		if (restoredAny)
		{
			m_redoCheckPoints.push( redoBatch );
			Engine::getSong()->setModified();
		}
		break;
	}
}



void ProjectJournal::redo()
{
	while( !m_redoCheckPoints.isEmpty() )
	{
		CheckPoint c = m_redoCheckPoints.pop();
		CheckPoint undoBatch;
		bool restoredAny = false;

		for (const auto& entry : c.m_objects)
		{
			JournallingObject *jo = m_joIDs[entry.first];

			if( jo )
			{
				DataFile curState( DataFile::Type::JournalData );
				jo->saveState( curState, curState.content() );
				undoBatch.add(entry.first, curState);

				bool prev = isJournalling();
				setJournalling( false );
				jo->restoreState( entry.second.content().firstChildElement() );
				setJournalling( prev );
				restoredAny = true;
			}
		}

		if (restoredAny)
		{
			m_undoCheckPoints.push( undoBatch );
			Engine::getSong()->setModified();
		}
		break;
	}
}

bool ProjectJournal::canUndo() const
{
	return !m_undoCheckPoints.isEmpty();
}

bool ProjectJournal::canRedo() const
{
	return !m_redoCheckPoints.isEmpty();
}



void ProjectJournal::addJournalCheckPoint( JournallingObject *jo )
{
	if( isJournalling() )
	{
		m_redoCheckPoints.clear();

		DataFile dataFile( DataFile::Type::JournalData );
		jo->saveState( dataFile, dataFile.content() );

		m_undoCheckPoints.push( CheckPoint( jo->id(), dataFile ) );
		if( m_undoCheckPoints.size() > maxUndoStates() )
		{
			m_undoCheckPoints.remove( 0, m_undoCheckPoints.size() - maxUndoStates() );
		}
	}
}



void ProjectJournal::addJournalCheckPoints(const QList<JournallingObject*>& objects)
{
	if (!isJournalling() || objects.isEmpty()) { return; }
	m_redoCheckPoints.clear();

	CheckPoint batch;
	for (JournallingObject* jo : objects)
	{
		if (!jo) { continue; }
		DataFile dataFile( DataFile::Type::JournalData );
		jo->saveState(dataFile, dataFile.content());
		batch.add(jo->id(), dataFile);
	}

	if (!batch.isEmpty())
	{
		m_undoCheckPoints.push(batch);
		if (m_undoCheckPoints.size() > maxUndoStates())
		{
			m_undoCheckPoints.remove(0, m_undoCheckPoints.size() - maxUndoStates());
		}
	}
}


jo_id_t ProjectJournal::allocID(JournallingObject* obj)
{
	jo_id_t id;
	for (jo_id_t tid = fastRand(); m_joIDs.contains(id = tid % EO_ID_MSB | EO_ID_MSB); tid++) {}
	m_joIDs[id] = obj;
	return id;
}


void ProjectJournal::reallocID( const jo_id_t _id, JournallingObject * _obj )
{
	//printf("realloc %d %d\n", _id, _obj );
//	if( m_joIDs.contains( _id ) )
	{
		m_joIDs[_id] = _obj;
	}
}




jo_id_t ProjectJournal::idToSave( jo_id_t id )
{
	return id & ~EO_ID_MSB;
}

jo_id_t ProjectJournal::idFromSave( jo_id_t id )
{
	return id | EO_ID_MSB;
}




void ProjectJournal::clearJournal()
{
	m_undoCheckPoints.clear();
	m_redoCheckPoints.clear();

	for( JoIdMap::Iterator it = m_joIDs.begin(); it != m_joIDs.end(); )
	{
		if( it.value() == nullptr )
		{
			it = m_joIDs.erase( it );
		}
		else
		{
			++it;
		}
	}
}

void ProjectJournal::stopAllJournalling()
{
	for( JoIdMap::Iterator it = m_joIDs.begin(); it != m_joIDs.end(); ++it)
	{
		if( it.value() != nullptr )
		{
			it.value()->setJournalling(false);
		}
	}
	setJournalling(false);
}



} // namespace lmms
