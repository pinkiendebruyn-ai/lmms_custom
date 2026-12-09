/*
 * AudioFileDevice.cpp - base-class for audio-device-classes which write
 *                       their output into a file
 *
 * Copyright (c) 2004-2014 Tobias Doerffel <tobydox/at/users.sourceforge.net>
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

#include <cstdio>
#include <cstdlib>

#include "AudioFileDevice.h"

namespace lmms
{

AudioFileDevice::AudioFileDevice( OutputSettings const & outputSettings,
					const ch_cnt_t _channels,
					const std::string & _file,
					AudioEngine*  _audioEngine ) :
	AudioDevice( _channels, _audioEngine ),
	m_outputFileName(_file),
	m_outputSettings(outputSettings)
{
	setSampleRate( outputSettings.getSampleRate() );

#if defined(_WIN32) || defined(_WIN64)
	auto wpath = std::wstring(_file.begin(), _file.end());
	m_outputFile = _wfopen(wpath.c_str(), L"wb");
#else
	m_outputFile = fopen(_file.c_str(), "wb");
#endif
	if( m_outputFile == nullptr )
	{
		std::fprintf( stderr, "Could not open file %s for writing.\n"
			"Please make sure you have write permission to the file and "
			"the directory containing the file and try again!\n", _file.c_str() );
		std::exit( EXIT_FAILURE );
	}
}



AudioFileDevice::~AudioFileDevice()
{
	if (m_outputFile) { fclose(m_outputFile); }
}



int AudioFileDevice::writeData( const void* data, int len )
{
	if( m_outputFile )
	{
		return static_cast<int>(fwrite(data, 1, len, m_outputFile));
	}

	return -1;
}

} // namespace lmms
