#pragma once

#include <cstdint>
#include <string>
#include <vector>

template <typename Container>
struct Handle {
	Container* data = nullptr;
	uint32_t idx = UINT32_MAX;

	// Default
	Handle() = default;

	Handle(Container& _data, uint32_t _idx) {
		data = &_data;
		idx = _idx;
	}

	inline void Set(Container& _data, uint32_t _idx) {
		data = &_data;
		idx = _idx;
	}
	inline void SetIdx(uint32_t _idx) {
		idx = _idx;
	}

	[[nodiscard]] inline bool IsValid() {
		return !(data == nullptr || idx == UINT32_MAX);
	}

	[[nodiscard]] inline auto& get() const {
		return (*data)[idx];
	}
};


struct vec2;

template <typename T>
struct vector2 {
	T x{}, y{};

	constexpr vector2() = default;
	constexpr vector2(T _x, T _y) {
		x = _x; y = _y;
	}

	bool operator==(const vector2<T>& t) const {
		return x == t.x && y == t.y;
	}

	void operator+=(const vector2<T>& t) {
		x += t.x; y += t.y;
	}
};

struct ivec2;

struct vec2 : vector2<float> {
	using vector2<float>::vector2;
	template <typename U>
	constexpr vec2(const vector2<U>& _vec) :
		vector2<float>(static_cast<float>(_vec.x), static_cast<float>(_vec.y)) {}
	explicit operator ivec2() const;
};

struct ivec2 : vector2<int32_t> {
	using vector2<int32_t>::vector2;
	operator vec2() const;
};

inline vec2::operator ivec2() const {
	return ivec2{
		static_cast<int32_t>(x),
		static_cast<int32_t>(y)
	};
}

inline ivec2::operator vec2() const {
	return vec2{
		static_cast<float>(x),
		static_cast<float>(y)
	};
}


struct vec2Handle
{
	Handle<std::vector<float>> x;
	Handle<std::vector<float>> y;

	void Set(std::vector<float>& _xdata, std::vector<float>& _ydata, uint32_t _idx) {
		x.Set(_xdata, _idx);
		y.Set(_ydata, _idx);
	}

	[[nodiscard]] inline float& GetX() {
		return x.get();
	}
	[[nodiscard]] inline float& GetY() {
		return y.get();
	}

	[[nodiscard]] inline vec2 Get() {
		return vec2(x.get(), y.get());
	}
};


struct Rect {
	float x, y; // Top left 
	float w, h; // Dimensions
};


enum class ObjectType {
	Static, Dynamic
};

struct ObjectCreationData {
	const ObjectType type = ObjectType::Dynamic;
	const vec2 position = { 0, 0 };
	const vec2 velocity = { 0, 0 };
	const uint32_t frameNumber = 0;
	const std::string animationName{ };
};


struct AnyData {
	void* data = nullptr;
	void (*deleter)(void*) = nullptr;

	AnyData() = default;
	AnyData(const AnyData&) = delete;
	AnyData& operator=(const AnyData&) = delete;

	AnyData(AnyData&& other) noexcept
		: data(other.data), deleter(other.deleter) {
		other.data = nullptr;
		other.deleter = nullptr;
	}

	AnyData& operator=(AnyData&& other) noexcept {
		if (this != &other) {
			Clear();
			data = other.data;
			deleter = other.deleter;
			other.data = nullptr;
			other.deleter = nullptr;
		}
		return *this;
	}

	// Auto cleans up memory
	~AnyData() {
		Clear();
	}

	// Set the data
	template <typename T>
	void Set(const T& value) {
		Clear();
		data = new T(value);
		deleter = [](void* ptr) {
			delete static_cast<T*>(ptr);
		};
	}

	// Get the data
	template <typename T>
	[[nodiscard]] T* Get() const {
		return static_cast<T*>(data);
	}

	// Clear the data
	void Clear() {
		if (data != nullptr && deleter != nullptr)
			deleter(data);
		data = nullptr;
		deleter = nullptr;
	}
};


template <ObjectType Type>
concept RegisteredObjectTypes = Type == ObjectType::Dynamic || Type == ObjectType::Static;

