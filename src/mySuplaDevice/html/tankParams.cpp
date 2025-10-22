/*
 Copyright (C) AC SOFTWARE SP. Z O.O.

 This program is free software; you can redistribute it and/or
 modify it under the terms of the GNU General Public License
 as published by the Free Software Foundation; either version 2
 of the License, or (at your option) any later version.

 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with this program; if not, write to the Free Software
 Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
*/

#include <string.h>
#include <SuplaDevice.h>
#include <supla/network/web_sender.h>
#include <supla/storage/config.h>
#include <supla/storage/storage.h>
#include <supla/tools.h>

#include "tankParams.h"

TankParams::TankParams() : HtmlElement(Supla::HTML_SECTION_BETA_FORM)
{
}

TankParams::~TankParams()
{
}

void TankParams::send(Supla::WebSender *sender)
{
  auto cfg = Supla::Storage::ConfigInstance();
  if (cfg)
  {
    int8_t def_tankHeight = 100;
    cfg->getInt8("tankHeight", &def_tankHeight);

    if (SuplaDevice.getCurrentStatus() == STATUS_REGISTERED_AND_READY)
    {
      // ukrycie innych ustawien
      // sender->send("<style>.box{display:none;} :nth-child(n + 4){display: block;}</style>");
    }
    sender->send("<div class=\"form-field\"><label for=\"tankHeight\">Wysokość montażu czujnika (cm)</label>");
    sender->send("<div><input name=\"tankHeight\" min=\"40\" max=\"2000\" type=\"number\"  value=\"");
    sender->send(def_tankHeight, 0);

    sender->send("\"></div></div>");
    sender->send("<h4><a href=\"mailto:leszeklezon@gmail.com\">Mail: Leszek Leżoń</a></h4>");
  }
}

bool TankParams::handleResponse(const char *key, const char *value)
{
  auto cfg = Supla::Storage::ConfigInstance();
  if (cfg)
    if (strcmp(key, "tankHeight") == 0)
    {
      Serial.printf(" - - -- --    Nowa wartosc ze strony: %d   - - - -- \n\n", value);
      int8_t tankHeight = stringToUInt(value);
      cfg->setInt8("tankHeight", tankHeight);
      return true;
    }
  return false;
};