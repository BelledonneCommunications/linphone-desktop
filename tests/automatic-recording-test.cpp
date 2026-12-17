/*
 * Copyright (c) 2010-2024 Belledonne Communications SARL.
 *
 * This file is part of linphone-desktop
 * (see https://www.linphone.org).
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "model/core/AutomaticRecordingGate.hpp"

#include <cstdlib>
#include <iostream>

namespace {
void require(bool condition, const char *description) {
	if (condition) return;
	std::cerr << description << '\n';
	std::exit(EXIT_FAILURE);
}

void startsOnceEvenAfterResumeOrReentrantCallback() {
	AutomaticRecordingGate<int> gate;
	int starts = 0;
	auto enabled = [] { return true; };
	auto start = [&] {
		++starts;
		gate.streamsRunning(1, enabled, [&] { ++starts; });
	};

	gate.streamsRunning(1, enabled, start);
	require(starts == 0, "An unknown call must not start recording");
	gate.callCreated(1);
	gate.streamsRunning(1, enabled, start);
	require(starts == 1, "The first media start must record once, even with a re-entrant callback");
	gate.streamsRunning(1, enabled, start);
	require(starts == 1, "Resuming or renegotiating must not restart the recording");
}

void consumesAnIneligibleFirstDecisionAndKeepsCallsIndependent() {
	AutomaticRecordingGate<int> gate;
	int starts = 0;
	bool eligible = false;
	auto canStart = [&] { return eligible; };
	auto start = [&] { ++starts; };

	gate.callCreated(1);
	gate.callCreated(2);
	gate.streamsRunning(1, canStart, start);
	require(starts == 0, "An ineligible call must not start recording");
	eligible = true;
	gate.streamsRunning(1, canStart, start);
	require(starts == 0, "A later eligibility change must not reopen an existing call's decision");
	gate.streamsRunning(2, canStart, start);
	require(starts == 1, "A separate eligible call must still start recording");
}

void clearsPendingDecisionsOnReleaseOrShutdown() {
	AutomaticRecordingGate<int> gate;
	auto enabled = [] { return true; };
	auto unexpectedStart = [] { require(false, "A released call must not start recording"); };
	gate.callCreated(1);
	gate.callReleased(1);
	gate.streamsRunning(1, enabled, unexpectedStart);
	gate.callCreated(2);
	gate.clear();
	gate.streamsRunning(2, enabled, unexpectedStart);
}
} // namespace

int main() {
	startsOnceEvenAfterResumeOrReentrantCallback();
	consumesAnIneligibleFirstDecisionAndKeepsCallsIndependent();
	clearsPendingDecisionsOnReleaseOrShutdown();
}
