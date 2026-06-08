/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef __CHATTEXT_BUILDER_H
#define __CHATTEXT_BUILDER_H

#include "Chat.h"
#include "ObjectMgr.h"

namespace Trinity
{
    class CustomChatTextBuilder
    {
        public:
            CustomChatTextBuilder(WorldObject* obj, ChatMsg msgType, std::string const& text, Language language = LANG_UNIVERSAL, WorldObject* target = nullptr)
                : _source(obj), _msgType(msgType), _text(text), _language(language), _target(target) { }

            void operator()(WorldPacket& data, LocaleConstant locale)
            {
                ChatHandler::BuildChatPacket(data, _msgType, _language, _source, _target, _text, 0, "");
            }

        private:
            WorldObject* _source;
            ChatMsg _msgType;
            std::string _text;
            Language _language;
            WorldObject* _target;
    };
}
// namespace Trinity

#endif // __CHATTEXT_BUILDER_H
