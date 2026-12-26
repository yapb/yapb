//
// YaPB Bot Takeover API.
//
// SPDX-License-Identifier: Unlicense
//
// Requires yapb_takeover.amxx to be loaded before plugins using this API.
//

#if defined _yapb_takeover_included
  #endinput
#endif

#define _yapb_takeover_included

#pragma reqlib yapb_takeover

/**
 * Checks whether a bot is currently controlled by a player.
 *
 * @param index     Bot index.
 *
 * @return          True if a player has taken over the bot.
 */
native bool:yb_is_bot_controlled (index);

/**
 * Gets the player that controls a bot.
 *
 * @param index     Bot index.
 *
 * @return          Controller player index, 0 if the bot is not controlled.
 */
native yb_get_bot_controller (index);

/**
 * Called after a player takes over a bot.
 *
 * @param index         Bot index.
 * @param controller    Player index that now controls the bot.
 */
forward yb_bot_controlled (index, controller);
