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

#pragma once

#include <unordered_set>

// Consume the decision before checking eligibility or starting the recorder:
// a resume, media update or re-entrant callback must not try again.
template <typename CallKey>
class AutomaticRecordingGate {
public:
	void callCreated(const CallKey &call) {
		mPending.insert(call);
	}

	void callReleased(const CallKey &call) {
		mPending.erase(call);
	}

	void clear() {
		mPending.clear();
	}

	template <typename CanStart, typename Start>
	void streamsRunning(const CallKey &call, CanStart canStart, Start start) {
		if (mPending.erase(call) != 0 && canStart()) start();
	}

private:
	std::unordered_set<CallKey> mPending;
};
