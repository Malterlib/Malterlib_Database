// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once

#include <Mib/Encoding/Bin128>

namespace NMib::NDatabase
{
	template <typename t_CType>
	TCDescending<t_CType>::TCDescending(DMibKeepsArgument t_CType &_Value)
		: m_Value(_Value)
	{
	}

	template <typename tf_CValue>
	TCDescending<tf_CValue> fg_Descending(DMibForwardsArgument tf_CValue &&_Value)
	{
		return TCDescending<NTraits::TCRemoveReference<tf_CValue>>(_Value);
	}

	template <bool tf_bDescending, typename tf_CValue>
	decltype(auto) fg_Descending(DMibForwardsArgument tf_CValue &&_Value)
	{
		if constexpr (tf_bDescending)
			return (TCDescending<NTraits::TCRemoveReference<tf_CValue>>(_Value));
		else
			return fg_Forward<tf_CValue>(_Value);
	}

	template <typename t_CValue>
	struct TCGetDescending
	{
		using CType = NTraits::TCRemoveQualifiers<t_CValue>;

		template <typename tf_CType>
		static tf_CType &&fs_GetValue(DMibForwardsArgument tf_CType &&_Value)
		{
			return fg_Forward<tf_CType>(_Value);
		}

		static constexpr bool mc_bDescending = false;
	};

	template <typename t_CValue>
	struct TCGetDescending<TCDescending<t_CValue>>
	{
		using CType = NTraits::TCRemoveQualifiers<t_CValue>;

		template <typename tf_CType>
		static decltype(auto) fs_GetValue(DMibForwardsArgument tf_CType &&_Value)
		{
			return _Value.m_Value;
		}

		static constexpr bool mc_bDescending = true;
	};

	template <typename t_CType>
	struct TCDatabaseStreamLexicographic<t_CType, true, TCEnableIf<TCDatabaseStreamLexicographicAutoDescending<t_CType>::mc_bValue>>
	{
		template <typename t_CStream>
		struct TCBinaryStream_Invert : public NStream::CBinaryStreamBigEndian
		{
			DMibStreamImplementOperators(TCBinaryStream_Invert);

			TCBinaryStream_Invert(t_CStream *_pStream)
				: mp_pStream(_pStream)
			{
			}

			void f_FeedBytes(void const *_pMem, umint _nBytes)
			{
				uint8 const *pSource = (uint8 const *)_pMem;
				if (_nBytes <= 1024)
				{
					uint8 Buffer[1024];
					for (umint iByte = 0; iByte < _nBytes; ++iByte)
						Buffer[iByte] = ~pSource[iByte];

					mp_pStream->f_FeedBytes(Buffer, _nBytes);
				}
				else
				{
					NContainer::CByteVector Buffer;
					Buffer.f_SetLen(_nBytes);
					auto pDestination = Buffer.f_GetArray();
					for (umint iByte = 0; iByte < _nBytes; ++iByte)
						pDestination[iByte] = ~pSource[iByte];

					mp_pStream->f_FeedBytes(pDestination, _nBytes);
				}
			}

			void f_ConsumeBytes(void *_pMem, umint _nBytes)
			{
				uint8 *pDestination = (uint8 *)_pMem;
				if (_nBytes <= 1024)
				{
					uint8 Buffer[1024];
					mp_pStream->f_ConsumeBytes(Buffer, _nBytes);
					for (umint iByte = 0; iByte < _nBytes; ++iByte)
						pDestination[iByte] = ~Buffer[iByte];
				}
				else
				{
					NContainer::CByteVector Buffer;
					Buffer.f_SetLen(_nBytes);
					auto pSource = Buffer.f_GetArray();
					mp_pStream->f_ConsumeBytes(pSource, _nBytes);

					for (umint iByte = 0; iByte < _nBytes; ++iByte)
						pDestination[iByte] = ~pSource[iByte];
				}
			}

			bool f_IsValid() const
			{
				return mp_pStream->f_IsValid();
			}

			bool f_IsAtEndOfStream() const
			{
				return mp_pStream->f_IsAtEndOfStream();
			}

			NStream::CFilePos f_GetPosition() const
			{
				return mp_pStream->f_GetPosition();
			}

			void f_SetPosition(NStream::CFilePos _Pos)
			{
				return mp_pStream->f_SetPosition(_Pos);
			}

			void f_SetPositionFromEnd(NStream::CFilePos _Pos)
			{
				return mp_pStream->f_SetPosition(_Pos);
			}

			void f_AddPosition(NStream::CFilePos _Pos)
			{
				return mp_pStream->f_SetPosition(_Pos);
			}

			bool f_IsValidReadPosition(NStream::CFilePos _Pos) const
			{
				return mp_pStream->f_IsValidReadPosition(_Pos);
			}

			void f_Flush(bool _bLocalCacheOnly)
			{
				mp_pStream->f_Flush(_bLocalCacheOnly);
			}

			void f_SetCacheSize(umint _CacheSize)
			{
				mp_pStream->f_SetCacheSize(_CacheSize);
			}

			NStream::CFilePos f_GetLength() const
			{
				return mp_pStream->f_GetLength();
			}

			umint f_ContainerLengthLimit() const
			{
				return NStream::fg_CapLengthLimit(f_GetLength() - f_GetPosition());
			}

			void f_SetLength(NStream::CFilePos _Length)
			{
				return mp_pStream->f_SetLength(_Length);
			}

			t_CStream &f_Stream()
			{
				return *mp_pStream;
			}

		protected:
			DMibStreamImplementProtected(TCBinaryStream_Invert);

		private:
			t_CStream *mp_pStream;
		};

		template <typename tf_CStream>
		static void fs_Encode(TCBinaryStream_Invert<tf_CStream> &_Stream, t_CType const &_Value)
		{
			TCDatabaseStreamLexicographic<t_CType, false>::fs_Encode(_Stream.f_Stream(), _Value);
		}

		template <typename tf_CStream>
		static void fs_Encode(tf_CStream &_Stream, t_CType const &_Value)
		{
			TCBinaryStream_Invert<tf_CStream> Stream(&_Stream);
			TCDatabaseStreamLexicographic<t_CType, false>::fs_Encode(Stream, _Value);
		}

		template <typename tf_CStream>
		static void fs_Decode(TCBinaryStream_Invert<tf_CStream> &_Stream, t_CType &o_Value)
		{
			TCDatabaseStreamLexicographic<t_CType, false>::fs_Decode(_Stream.f_Stream(), o_Value);
		}

		template <typename tf_CStream>
		static void fs_Decode(tf_CStream &_Stream, t_CType &o_Value)
		{
			TCBinaryStream_Invert<tf_CStream> Stream(&_Stream);
			TCDatabaseStreamLexicographic<t_CType, false>::fs_Decode(Stream, o_Value);
		}
	};
}
