/***************************************************
Copyright (c) 2017 Luis Llamas
(www.luisllamas.es)

Licensed under the Apache License, Version 2.0 (the "License"); you may not use this file except in compliance with the License. You may obtain a copy of the License at http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software distributed under the License is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. See the License for the specific language governing permissions and limitations under the License
 ****************************************************/

#include "StoryBoardLib.h"

StoryBoard::StoryBoard(const size_t capacity)
{
	_items = new Task[capacity]();
	_itemsEnd = capacity ? _items + capacity - 1 : _items;

	_firstAccessor = _items;
	_lastAccessor = _items;
	_capacity = capacity;
	_count = 0;
	_lastMillis = 0;
}

StoryBoard::~StoryBoard() { delete[] _items; }

StoryBoard::StoryBoard(const StoryBoard& other) : StoryBoard(other._capacity)
{
	for (size_t i = 0; i < _capacity; ++i) _items[i] = other._items[i];
	_firstAccessor = _items + (other._firstAccessor - other._items);
	_lastAccessor = _items + (other._lastAccessor - other._items);
	_count = other._count;
}

StoryBoard& StoryBoard::operator=(const StoryBoard& other)
{
	if (this == &other) return *this;
	Task* items = new Task[other._capacity];
	for (size_t i = 0; i < other._capacity; ++i) items[i] = other._items[i];
	delete[] _items;
	_items = items;
	_capacity = other._capacity;
	_itemsEnd = _capacity ? _items + _capacity - 1 : _items;
	_firstAccessor = _items + (other._firstAccessor - other._items);
	_lastAccessor = _items + (other._lastAccessor - other._items);
	_count = other._count;
	return *this;
}

size_t StoryBoard::Capacity() const
{
	return _capacity;
}

size_t StoryBoard::Count() const
{
	return _count;
}

void StoryBoard::AddDelay(int time)
{
	addTask(time, nullptr, nullptr, 1, nullptr);
}

void StoryBoard::AddDelay(int time, Action callback)
{
	addTask(time, nullptr, nullptr, 1, callback);
}

void StoryBoard::AddSingle(int time, Action action)
{
	addTask(time, action, nullptr, 1, nullptr);
}

void StoryBoard::AddSingle(int time, Action action, Action callback)
{
	addTask(time, action, nullptr, 1, callback);
}

void StoryBoard::AddRepetitive(int time, Action action, unsigned int repetitions)
{
	addTask(time, action, nullptr, repetitions, nullptr);
}

void StoryBoard::AddRepetitive(int time, Action action, unsigned int repetitions, Action callback)
{
	addTask(time, action, nullptr, repetitions, callback);
}

void StoryBoard::AddContinuous(int time, Action action)
{
	addTask(time, action, nullptr, 0, nullptr);
}

void StoryBoard::AddContinuous(int time, Action action, Action callback)
{
	addTask(time, action, nullptr, 0, callback);
}

void StoryBoard::AddAlternant(int time, Action action, Action alternateAction, unsigned int repetitions)
{
	addTask(time, action, alternateAction, repetitions, nullptr);
}

void StoryBoard::AddAlternant(int time, Action action, Action alternateAction, unsigned int repetitions, Action callback)
{
	addTask(time, action, alternateAction, repetitions, callback);
}

void StoryBoard::AddAlternantContinuous(int time, Action action, Action alternateAction)
{
	addTask(time, action, alternateAction, 0, nullptr);
}

void StoryBoard::AddAlternantContinuous(int time, Action action, Action alternateAction, Action callback)
{
	addTask(time, action, alternateAction, 0, callback);
}

void StoryBoard::Update()
{
	if (_count == 0) return;

	_currentMillis = millis();

	if (IsEmpty()) return;

	if (_currentMillis - _firstAccessor->trigger >= _firstAccessor->time)
		processTask(_firstAccessor);
}

void StoryBoard::addTask(int time, Action action, Action alternateAction, unsigned int repetitions, Action callback)
{
	if (IsFull()) return;

	if (_count > 0)
		incAccessor(&_lastAccessor);

	incCounter();

	_lastAccessor->action = action;
	_lastAccessor->alternateAction = alternateAction;
	_lastAccessor->repetitions = repetitions;
	_lastAccessor->callback = callback;
	_lastAccessor->time = time < 0 ? 0UL : static_cast<unsigned long>(time);
	// Each delay starts when its task reaches the head of the queue.
	_lastAccessor->trigger = millis();
}

void StoryBoard::removeTask()
{
	if(_count > 1)
		incAccessor(&_firstAccessor);

	decCounter();
	if (_count) _firstAccessor->trigger = millis();
}

void StoryBoard::processTask(Task* task)
{
    // Callbacks may enqueue tasks into the slot being consumed.
    const Task current = *task;
    removeTask();
    if (current.action != nullptr) current.action();

    if (current.repetitions == 0 || current.repetitions > 1)
    {
        const unsigned int remaining = current.repetitions == 0 ? 0 : current.repetitions - 1;
        if (current.alternateAction == nullptr)
            AddRepetitive(current.time, current.action, remaining, current.callback);
        else
            AddAlternant(current.time, current.alternateAction, current.action, remaining, current.callback);
    }
    else if (current.callback != nullptr)
    {
        current.callback();
    }
}

bool StoryBoard::IsFull() const
{
	return _count >= _capacity;
}

bool StoryBoard::IsEmpty() const
{
	return _count == 0;
}

inline void StoryBoard::incAccessor(Task** accessor)
{
	++(*accessor);
	if ((*accessor) > _itemsEnd)
		(*accessor) = _items;
}

inline void StoryBoard::decAccessor(Task** accessor)
{
	--*accessor;
	if (*accessor < _items)
		*accessor = _itemsEnd;
}

void StoryBoard::incCounter()
{

	if (_count < _capacity)
		++_count;
}

void StoryBoard::decCounter()
{
	if (_count > 0)
		--_count;
}
