/*
 * base64.h - namespace base64 with methods for encoding/decoding binary data
 *            to/from base64
 *
 * Copyright (c) 2006-2009 Tobias Doerffel <tobydox/at/users.sourceforge.net>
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

#ifndef LMMS_BASE64_H
#define LMMS_BASE64_H

#include <string>

#include <QByteArray>
#include <QMetaType>
#include <QString>
#include <QVariant>

namespace lmms::base64
{

	inline void encode(std::string& _dst, const char* _data, int _size)
	{
		static const char kBase64Chars[] =
			"ABCDEFGHIJKLMNOPQRSTUVWXYZ"
			"abcdefghijklmnopqrstuvwxyz"
			"0123456789+/";
		_dst.clear();
		_dst.reserve(4 * ((_size + 2) / 3));
		auto i = 0;
		while (i < _size)
		{
			unsigned char a = i < _size ? static_cast<unsigned char>(_data[i++]) : 0;
			unsigned char b = i < _size ? static_cast<unsigned char>(_data[i++]) : 0;
			unsigned char c = i < _size ? static_cast<unsigned char>(_data[i++]) : 0;
			unsigned int triple = (a << 16) | (b << 8) | c;
			_dst += kBase64Chars[(triple >> 18) & 0x3F];
			_dst += kBase64Chars[(triple >> 12) & 0x3F];
			_dst += kBase64Chars[(triple >> 6) & 0x3F];
			_dst += kBase64Chars[triple & 0x3F];
		}
		for (int j = 0; j < (3 - _size % 3) % 3; ++j) { _dst[_dst.size() - 1 - j] = '='; }
	}

	inline void encode(const char * _data, const int _size,
								QString & _dst )
	{
		std::string encoded;
		encode(encoded, _data, _size);
		_dst = QString::fromStdString(encoded);
	}

	template<class T>
	inline void decode( const QString & _b64, T * * _data, int * _size )
	{
		QByteArray data = QByteArray::fromBase64( _b64.toUtf8() );
		*_size = data.size();
		*_data = new T[*_size / sizeof(T)];
		memcpy( *_data, data.constData(), *_size );
	}

	// for compatibility-code only
	QVariant decode(const QString& b64,
		QMetaType::Type forceType = QMetaType::UnknownType);

} // namespace lmms::base64

#endif // LMMS_BASE64_H
