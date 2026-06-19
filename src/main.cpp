// SPDX-FileCopyrightText: 2026 KWin Steam Stream Cursor contributors
// SPDX-License-Identifier: GPL-2.0-or-later

#include "steamstreamcursor.h"

namespace KWin
{

class SteamStreamCursorEffectFactory : public EffectPluginFactory
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID EffectPluginFactory_iid FILE "steamstreamcursor.json")
    Q_INTERFACES(KPluginFactory)

public:
    bool isSupported() const override
    {
        return SteamStreamCursorEffect::supported();
    }

    bool enabledByDefault() const override
    {
        return false;
    }

    Effect *createEffect() const override
    {
        return new SteamStreamCursorEffect();
    }
};

} // namespace KWin

#include "main.moc"
