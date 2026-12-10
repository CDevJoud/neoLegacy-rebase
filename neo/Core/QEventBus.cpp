/*
 * PROJECT-SPECIFIC LICENSE AND USAGE PERMISSION
 *
 * Original Work:
 * QEventBus
 *
 * Original Project:
 * Damascene
 *
 * Original Source:
 * https://github.com/CDevJoud/Damascene/blob/main/Engine/Core/QEventBus.hpp
 *
 * Original Copyright:
 * Copyright (c) CDevJoud 2026-2027
 *
 * Project-Specific Permission:
 *
 * Permission is hereby granted to the maintainers and contributors
 * of Neo-Legacy to use, modify, and distribute this file
 * exclusively as part of, or in connection with, the aforementioned
 * project.
 *
 * This permission does not extend to standalone redistribution,
 * reuse in other projects, relicensing, or sublicensing without
 * prior written permission from the respective copyright holder.
 *
 * NOTICE PRESERVATION:
 *
 * The original copyright notice, author attribution, source
 * reference, and this license notice must remain intact in all
 * copies, modifications, and redistributions of this file.
 *
 * The original attribution to QEventBus and the Damascene project
 * must not be removed, obscured, or misrepresented.
 *
 * All rights not expressly granted herein are reserved.
 *
 * DISCLAIMER:
 *
 * This software is provided "AS IS", without warranty of any kind,
 * express or implied, including but not limited to warranties of
 * merchantability or fitness for a particular purpose.
 */
#include "QEventBus.hpp"

namespace neo::core {
	QEventBus::QEventBus(const std::string_view& eventNamespace) : eventNamespace(eventNamespace) {}

	void QEventBus::process() {
		std::queue<std::unique_ptr<IEvent>> localQueue;
		{
			std::lock_guard<std::mutex> lock(QEventBus::queueMutex);
			std::swap(localQueue, QEventBus::queue);
		}
		this; // why am i here? ohh yes! it was for debugging purposes :)
		while (!localQueue.empty()) {
			QEventBus::dispatch(*localQueue.front());
			localQueue.pop();
		}
	}
	void QEventBus::runAsync() {
		QEventBus::bIsRunning = true;
		QEventBus::thread = std::thread([this] {
			// std::memory_order_relaxed is okay here, because order is irrelevant
			while (QEventBus::bIsRunning.load(std::memory_order_relaxed)) {
				std::unique_ptr<IEvent> event;
				{
					// Again, relaxed is okay, since the mutex ensures correct memory order.
					std::unique_lock<std::mutex> lock(QEventBus::queueMutex);
					QEventBus::conditionalVariable.wait(lock, [&]() { return !QEventBus::queue.empty() || !QEventBus::bIsRunning.load(std::memory_order_relaxed); });
					if (!QEventBus::bIsRunning.load(std::memory_order_relaxed)) break;
					event = std::move(QEventBus::queue.front());
					QEventBus::queue.pop();
				}
				QEventBus::dispatch(*event);
			}
		});
	}

	void QEventBus::stop() {
		QEventBus::bIsRunning.store(false, std::memory_order_release);
		QEventBus::conditionalVariable.notify_all();
		if (QEventBus::thread.joinable()) QEventBus::thread.join();
	}

	size_t QEventBus::getQueueSize() const {
		return QEventBus::queue.size();
	}

	QEventBus::~QEventBus() {
		QEventBus::stop();
	}

	const std::string_view& QEventBus::getNamespace() const {
		return QEventBus::eventNamespace;
	}

	void QEventBus::dispatch(const IEvent& e) {
		std::lock_guard<std::mutex> lock(QEventBus::mutex);
		auto it = QEventBus::handlers.find(typeid(e));
		if (it != QEventBus::handlers.end()) {
			for (auto& handler : it->second) {
				handler(e);
			}
		}
	}
}