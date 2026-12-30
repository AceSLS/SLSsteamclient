#pragma once

#include "sdk/sdk.hpp"

#include <coroutine>
#include <functional>
#include <mutex>
#include <optional>
#include <utility>
#include <vector>


//Fire and forget style task
//Cleans itself up implictly since final_suspend never suspends
//So we don't need a destructor
struct Task_t
{
	struct promise_type
	{
		std::exception_ptr exception;

		Task_t get_return_object() { return { std::coroutine_handle<promise_type>::from_promise(*this) }; }
		std::suspend_never initial_suspend() noexcept { return { }; }
		std::suspend_never final_suspend() noexcept { return { }; }
		void return_void() { }
		void unhandled_exception() { exception = std::current_exception(); }
	};

	std::coroutine_handle<promise_type> handle;
	Task_t(std::coroutine_handle<promise_type> handle) : handle(handle) { }
	Task_t(const Task_t& other) = delete;
	Task_t(Task_t&& other) : handle(std::exchange(other.handle, {})) { }
};

//Symmetric task
//Can be chained in other tasks, cleans itself in the destructor
//instead of implicitly when finishing
template<typename T>
struct SymmetricTask_t
{
	struct promise_type
	{
		std::optional<T> value;
		std::coroutine_handle<> linked;
		std::exception_ptr exception;

		SymmetricTask_t get_return_object() { return { std::coroutine_handle<promise_type>::from_promise(*this) }; }
		std::suspend_never initial_suspend() noexcept { return { }; }
		struct Linked
		{
			bool await_ready() noexcept { return false; }
			std::coroutine_handle<> await_suspend(std::coroutine_handle<promise_type> h) noexcept
			{
				return h.promise().linked ? h.promise().linked : std::noop_coroutine();
			}
			void await_resume() noexcept { }
		};
		Linked final_suspend() noexcept { return { }; }
		void return_value(T v) { value = std::move(v); }
		void unhandled_exception() { exception = std::current_exception(); }
	};

	std::coroutine_handle<promise_type> handle;
	SymmetricTask_t(std::coroutine_handle<promise_type> handle) : handle(handle) { }
	SymmetricTask_t(const SymmetricTask_t& other) = delete;
	SymmetricTask_t(SymmetricTask_t&& other) : handle(std::exchange(other.handle, {})) { }
	~SymmetricTask_t() { if (handle) { handle.destroy(); }}

	bool await_ready() const { return handle.done(); }

	void await_suspend(std::coroutine_handle<> h)
	{
		handle.promise().linked = h;
	}

	T await_resume() const
	{
		if (handle.promise().exception)
		{
			std::rethrow_exception(handle.promise().exception);
		}

		return *handle.promise().value;
	}
};

struct WaitForAPICallResult_t
{
	const EAPICall type;
	const HAPICall handle;
	void* callback;
	const size_t callbackSize;
	bool failed = false;
	bool hasResult = false;
	EAPICallFailureReason failureReason;
};

struct WaitForAPICall_t
{
	WaitForAPICallResult_t result;

	std::coroutine_handle<> handle;

	WaitForAPICall_t(const EAPICall type, const HAPICall handle, void* callback, const size_t callbackSize)
		: result { type, handle, callback, callbackSize } { }

	constexpr bool await_ready() { return false; }
	void await_suspend(std::coroutine_handle<> h);
	constexpr auto await_resume()
	{
		return std::move(result);
	}
};

struct WaitForCallbackBase_t
{
	const ECallback type;
	std::function<bool(const void*)> check;

	template<typename Fn>
	WaitForCallbackBase_t(const ECallback type, Fn fn) : type(type), check(fn) { }
	
	const void* callback = nullptr;
	std::coroutine_handle<> handle;

	constexpr bool await_ready() { return false; }
	void await_suspend(std::coroutine_handle<> h);
};

template<typename T>
struct WaitForCallback_t : WaitForCallbackBase_t
{
	template<typename Fn>
	WaitForCallback_t(const ECallback type, Fn&& fn) :
		WaitForCallbackBase_t(type, [fn](const void* cb)
		{
			return fn(static_cast<const T*>(cb));
		})
	{ }

	constexpr auto await_resume()
	{
		return static_cast<const T*>(callback);
	}
};

namespace Tasks
{
	extern std::vector<WaitForAPICall_t*> apicalls;
	extern std::vector<WaitForCallbackBase_t*> callbacks;
	extern std::mutex apicallsMutex;
	extern std::mutex callbacksMutex;

	void addAPICall(WaitForAPICall_t& cb);
	void addCallback(WaitForCallbackBase_t& cb);
	void onCallback(const CCallback& cb);
	void onAPICallResult();
}
