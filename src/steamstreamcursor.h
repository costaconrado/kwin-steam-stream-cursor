// SPDX-FileCopyrightText: 2026 KWin Steam Stream Cursor contributors
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "effect/effect.h"

#include <memory>

namespace KWin
{

class Cursor;
class CursorItem;

class SteamStreamCursorEffect : public Effect
{
    Q_OBJECT

public:
    SteamStreamCursorEffect();
    ~SteamStreamCursorEffect() override;

    static bool supported();

    bool isActive() const override;

private:
    void showStreamCursor();
    void hideStreamCursor();

    Cursor *m_cursor;
    std::unique_ptr<CursorItem> m_cursorItem;
};

} // namespace KWin
