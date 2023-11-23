#ifndef CORE_ARRAY_H
#define CORE_ARRAY_H

#include "types.h"

namespace core
{
	/*
	* Array class
	* Fixed size array with cursor 
	*/
	template<typename T, u32 N>
	class Array
	{
		T data[N];
		u32 currentSize = 0;

		public:
			T& operator[](u32 index) { return data[index]; }
			const T& operator[](u32 index) const { return data[index]; }

			T& At(u32 index) { return data[index]; }
			const T& At(u32 index) const { return data[index]; }

			T& Front() { return data[0]; }
			const T& Front() const { return data[0]; }

			T& Back() { return data[currentSize - 1]; }
			const T& Back() const { return data[currentSize - 1]; }

			u32 Size() const { return currentSize; }
			u32 MaxSize() const { return N; }
			bool Empty() const { return currentSize == 0; }

			void PushBack(const T& value)
			{
				if (currentSize < N)
				{
					data[currentSize] = value;
					currentSize++;
				}
			}

			T PopBack()
			{
				T value = data[currentSize - 1];
				if (currentSize > 0)
					currentSize--;

				return value;
			}

			void Clear() { currentSize = 0; }
	};
}

#endif // CORE_ARRAY_H