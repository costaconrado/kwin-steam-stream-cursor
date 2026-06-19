// SPDX-FileCopyrightText: 2026 KWin Steam Stream Cursor contributors
// SPDX-License-Identifier: GPL-2.0-or-later

#include "steamstreamcursor.h"

#include "cursor.h"
#include "effect/effecthandler.h"
#include "scene/cursoritem.h"
#include "scene/workspacescene.h"

namespace KWin
{

SteamStreamCursorEffect::SteamStreamCursorEffect()
    : m_cursor(Cursors::self()->mouse())
{
    showStreamCursor();
}

SteamStreamCursorEffect::~SteamStreamCursorEffect()
{
    hideStreamCursor();
}

bool SteamStreamCursorEffect::supported()
{
    return effects->isOpenGLCompositing();
}

bool SteamStreamCursorEffect::isActive() const
{
    return m_cursorItem != nullptr;
}

void SteamStreamCursorEffect::showStreamCursor()
{
    if (m_cursorItem) {
        return;
    }

    effects->hideCursor();

    m_cursorItem = std::make_unique<CursorItem>(effects->scene()->overlayItem());
    m_cursorItem->setPosition(m_cursor->pos());

    connect(m_cursor, &Cursor::posChanged, m_cursorItem.get(), [this]() {
        m_cursorItem->setPosition(m_cursor->pos());
    });
}

void SteamStreamCursorEffect::hideStreamCursor()
{
    if (m_cursorItem) {
        m_cursorItem.reset();
    }
    effects->showCursor();
}

} // namespace KWin
