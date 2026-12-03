# 1.7

## Roles
- Rogues now begin the game with a master key instead of lockpicks, allowing them
  to access shortcuts more easily than any other role.
- Only tourists can encounter characters from other roles as minibosses, as opposed
  to previously in which they were considered valid minibosses for anyone.

## Races
- Dwarf
  - Gold items and items made of precious metals (including coins) weigh less for
    dwarves, but wood items weigh far more. This reduction is particularly intense
    for gold.
  - Recognize detect treasure, gold detection, and booze.
  - Deal double damage while confused.
- Anacrusis
  - Unique starting text added.
  - Clamped fading rate to 100 turns / seconds with no way to modify it.
  - Start with flying.
  - After 20,000 turns, voice is considered to have fully faded. Can no
    longer talk.
- Elf
  - Reverted alignment penalty and vomitting for eating meat.
  - Increase the dex cap of elves to 20.
  - Rather than infravision, elves can see one square further in the dark.
- Gnome
  - Increase resizing kit charges.
  - Generally much easier now due to the ability to pay shopkeepers for recharging,
    making spending resizing kit charges much easier to acquire.
  - Gnomes start with a random level 1 spellbook.

## Tuner System
- Scrolls of enchant armor and enchant weapon have been replaced by tuners.
- Tuners are a new class of items which can be slotted into weapons and armor
  with free tuning slots.
- Slotting a tuner alters the item in some way, such as by changing its enchantment
  or giving it an object property.
- A tuner can be freely removed at any time and slotted into a different item.
- Items with tuner slots are denoted with square brackets at the end of the item name.

## Status Effects
- Bleeding
  - Lose 1 hp per turn and shed blood on the ground. You cannot bleed out
    and die unless you are unlucky.
- Dripping
  - Replaced the wet status indicator with a bleeding status indicator.
  - Liquids now drip on every turn.
  - Being hit by a potion no longer makes you drip with that potion. This was causing
    too many massive explosions in the late game and disincentivizing movement,
    reducing fun.

## Objects
- Starting items are no longer made of wood.
- Always display the material of an item if it would burn the player.
- Ensure that resizing kits can be recharged.
- All weapons now have some sort of special functionality (documented in the tutorial
  and in weapon descriptions). The chance of this ability activating is dependent
  upon skill level with the weapon.
- Cleaver no longer hits peaceful monsters.
- Harmonic boots worn by monsters now function as they would for players.
- Hammers have a chance of "splattering" monsters, covering the environment
  in monster blood.
- New Object: Master key
  - Never breaks, opens any lock.
  - Can be used to unlock shortcuts.
- Yendorian lockstone
  - Can be used to unlock shortcuts.
  - One is found in the temple to moloch.
- New Object: Longspear
  - Unlike a regular spear, it may hit three foes in a row.
- New Object: Greatclub
  - Two-handed club that deals greater damage.

## Monsters
- Shopkeepers are much more dangerous.
  - Considered expert in weapon skills.
  - Randomly generate with a powerful weapon.
  - Have a wand of sleep instead of striking and hazardous waste instead of magic missile.
- Remove advanced monsters and baby monsters.
  - Advanced monsters were tedious to fight and uninteresting.
  - Baby feature caused bugs and was uninteresting.
- Removed vortex growth.
  - No one knew this existed, it caused a bottleneck in the code, and
    it could create unfairly difficult monsters.
- Iron golems drip oil occasionally.
- Monsters are able to release a wider variety of substances when dying.
- Some monsters are able to inflict bleeding wounds.
- Monsters killed by explosions now explode into many pieces.
  - Known issue: does not occur with monsters exploded outside the player's turn.
- Some monsters (currently puddings and certain vorticies) can merge with their
  fellows.
- Recolored dwarf zombies to account for ghasts.
- New monsters:
  - Added a number of monsters to allow for greater biome variations.
    - Ghast (Z): as it appears in many other variants, but can inflict bleeding wounds.
                 Only spawns in grassy biomes.
    - Frost (Z): Icy zombie that has a cold-based gaze attack. Only spawns in cold biomes.
    - Scorch (Z): Hot zombie that has a fire-based gaze attack. Only spawns in sandy biomes.
    - Sand Spider (s).
- Changed many biome generation frequencies for monsters in order to make biomes
  more distinct.
- Monster reflagging has led to minor changes to which monsters kick ashes or prefer
  certain oprops.
- Gnomes know all traps in the gnomish mines, and monsters flagged as devious known all traps
  generally.
- Removed The Blob.
- Many new unique midbosses:
  - Seth
  - Alfred the Alfchemist
  - Kroo the Kobold King
  - Xerniax the Cursed
  - Virgel

## Dungeon
- Shopkeeper Services
  - From Slash'Em, but modified slightly.
    - First, the code has been massively cleaned up. This will not result in any
      visible changes for the player aside from some grammatical changes and
      basic vs. premier services being selected via menu.
    - Appraisal is not available, as it would be useless.
- Vlad's Lair now contains a spellbook with his special spell Blood Bind, which
  causes all blood coatings on a level to explode. It is a level 7 matter spell
  which has a reduced cost if standing in blood.
- There is a ladder that connects mine's end with medusa's island. It can only be
  unlocked with a yendorian lockstone or a master key.
- Priests in the temple to moloch now spawn hostile and asleep.
- The oracle can now be asked for enlightenment or to locate specific dungeon levels.
- Science labs contain potions.

## New Artifacts
- Bloodline (Silver orcish short sword)
  - Causes bleeding and flays.
  - Engraves in blood.
- Durandal (Two-Handed Sword)
  - Very high chance of shattering opponent's weapons.
  - Invoke to confuse all monsters on the level.
- Tessesract (Javelin)
  - Teleports the thrower to the location it is thrown.

## Balance
- Object materials give more drastic adjustments to partial resistances.
- Expand backstababble monsters to match xnethack: fleeing, trapped, immobilized,
  sleeping, stunned, confused, or blinded
- Remove finesse weapon flag.
- Removed gem alchemy.

# 1.6.1

## Objects
- Harmonic weapon effects now occur when the player or
  monsters use ranged weapons or polearms.
- Harmonic launchers bestow their oprops upon the ammo that they
  fire (if it does not already have an oprop). Harmonic missiles
  cannot be recovered.
- Partial resistances vary based on object appearance. A number of
  objects have had their resistances altered to compensate for this.

## Game Balance
- Potions of gain ability grant 2 ability points.
- Hungry weapons only have a 25% chance to drain levels.
- Blessed longbow of diana creates harmonic arrows.
- Monsters in Gehennom or the endgame spawn with harmonic ammunition.
- Allow viewing of partial resistances in regular play.
- Remove effect of enchantment on magic cancellation, preventing leakage
  of BUC status.
- If over 200% poison resistant, potions of sickness function as potions of
  full healing.
- Buff resistance provided by dragon scales.
- Protection from explosions now provides complete explosion immunity.
- Buff crackling and blazing oprops, and allow briny and mordant to spread liquid.
- Force-attacking with an oprop weapon can do things now.

# 1.6

## Game Balance
- Drinking a potion or using it for alchemy no longer results in an empty bottle.
  - Empty bottles can still be obtained through other means.
- Changed potion of gain ability to function as it does in xnethack, copying the code and
  updating it for 5.0 compatability.
  - Potions of gain ability do not appear randomly, but as rewards for optional branches
    and in the valley.
- Remove terrain boosts feature.
- Remove ability score skill changes through #enhance and restore the exercise system.
- Fix being able to wish oprops on artifacts.
- Scrolls of transmute material cost more to write.
- Dragonhide cannot be explicitly specified as a material. Wishing for a dragonhide
  item results in a normal item of that types, while transmuting dragonhide results
  in a random material.
- Increasing the pet handling skill increases the max number of pets you can have
  (and increase it by 1 generally).

## Resistance System
- Intrinsic resistances granted by corpses are now temporary.
- Instead of intrinsics, crowning now grants you knowledge of your
  special spell, a role-dependent tame companion, and adds an oprop
  to your wielded weapon.
- Armor grants percentile resistances. Your total resistance is determined
  by the sum of all armor you are wearing.
  - For < 0% resistance, damage of the given type is increased.
  - For 0-99% resistance, damage of the given type is reduced.
  - For 100-199% resistance, damage of the given type is ignored.
  - For >= 200% resistance, damage of the given type is absorbed.
- Intrinsic or extrinsic resistance of the same type yields 100% resistance
  and sets the minimum resistance to the given damage type to 100%.
- When sleep damage is absorbed, you become temporarily very fast.
- Different races begin the game with different levels of resistance.

## Races
- New Race: Anacrusis
  - Angels that sang the world into existence.
  - Begin the game with 200% resistance to all elements, but this resistance
    drops as their voice fails and they waste away. Drops at a rate of 1%
    every 50 turns by default, eventually going negative. This rate can be
    altered in the options and also set to move by seconds instead of by turns.
  - Begin with higher attribute totals than other races.

## Monsters
- New Monsters:
  - (Head) Butler/Maid/Servant
  - Giant Slug
    - Suggested by Tokage.
  - Ogre Mage
    - Functions differently from other variants. Supporter monster that hangs
      back and heals allies.
- Some monsters are now supporters, and hang back to heal their allies.

## Roles
- Complete overhaul of how the grappler role functions.

## Spellcasting
- As in xnethack, spell success calculations are replaced by energy cost
  calculations.
- The energy required to cast a spell also varies based on the terrain the
  player is standing on and the school of the spell.
- The cost of a spell is modified by the terrain that the player is standing
  on. A spell's "preferred terrain" is displayed in the spellcasting menu. The
  amount by which it varies is determined by a combination of the player's role
  and race.

## Options
- biome_overview
- removed char_blurbs option
- renamed dnh_enlightenment to attributes_menu (dnh_enlightenment maintained
  as an alias)

## Objects
- New Object: Gas Mask
  - Blocks poison gas and potion clouds.
  - Blocks eating when worn.
- Removed potion of normality
  - Effect was unclear, not useful, and overall not fun.
- New Object: Ring of Protection from Explosions
  - Halves explosive damage.
  - Randomized appearance is "sticky ring," which has a 2/3 chance of sticking to
    player's finger when trying to take it off.
- New Object: Bag of Winds
  - Applying a bag of winds sucks up nearby gases.
  - Tipping a bag of winds releases a cloud of the last consumed gas, size dependent
    upon how many gases have been consumed.
  - The bag grows less reliable the more gases are sucked up and the more often it
    has been tipped.
- New Object: Hunk of Charcoal
  - Created occasionally when a fire burns a wooden item into nothing.
- Added many new effects to object properties, dependent on the slot that the item
  in question is worn in.

## Dungeon Generation
- Give Vlad a nicer throne room and modified the first level of Vlad's tower.
- Move Vlad's tower to Gnomish Mines, similar to dNetHack.
- Unlink monster difficulty from player level and link it instead to dungeon depth.
- Items with higher enchantment values are more likely to generate as
  the player descends deeper into the dungeon.
- Limit death drops to specific powerful monsters.

## Misc
- YAFM for closed shops.
- Prevent shopkeepers from locking players inside their shops at night.
- Massively reduce resizing kit weight.
- T-shirts and 50% of robes spawn pre-dyed.
- Added the mintroduce patch from SpliceHack (code from xNetHack)
- Salt does more damage to mummies than previously.
- Venoms leave behind coatings on the floor.
- Being hit with acid venom causes the victim to drip acid.
- Being gifted selenic seat unrestricts the riding skill.
- Allow pushed boulders to trigger timed traps.
- Monsters that zap wands of aqua bolt now spread water.
- Cannot repeatedly sit on a rust trap to permanently drip water.
- Cancellation destroys force fields.
- Attacking a force field with a crysknife destroys it.
- Breaking a wand of locking creates a force field.
- Port FIQHack xp curve from xNetHack.
- Tourists begin the game with iron or gold credit cards.
- The material of an unlocking tool determines how fragile it is.
- Ensure Aleaxes spawn with same resistances as player.
- Increased variance of default monster weapon selection.
- You are considered to be fumbling when you drip oil.
- Bonfires now light items on fire and properly evaporate liquids.
- Prone monsters cannot be hit by bisecting attacks (already doubled over).
- Change "acidic" oprop to "mordant"
- Salt burns ghosts instead of mummies.
- Various improvements to tripping and proneness pulled from ChrisANG's
  reimplementation in dnethack.

# 1.5.1
## Objects
- Scrolls of transmute material now allow the player to select the material
  for transmutation.
- Cursed scrolls of transmute material now select from a list of "bad" materials
  rather than just changing items to plastic.
- Move snowballs and bottles into the chain class, renamed the junk class of items.
- Slipping on a banana peel actually makes one hurtle.

## Monsters
- Rebalance some monsters that were too strong.
- Fix Medusa being killed by some forms of reflection.
- New Monsters:
  - Giant Silverfish
    - Eats paper and cloth objects.

## Races
- Elven wizards recieve aqua bolt instead of kobold wizards.

## Roles
- The rogue quest is now to steal the quest artifact from another role, determined
  randomly at the beginning of the game.
  - Instead of the Wizard of Yendor, the player will be met at the Plane of Earth
    by the quest leader whose artifact they stole.
  - The planes are populated with player monsters of the role which was stolen from.

## Level Generation
- Improve coatings in special levels.

## Misc
- Added a wizmode command for advancing the time of day.

# 1.5.0-fix
## Misc
- Many improvements to wands of growth.
  - Zapping at preexisting grass creates a tree.
  - Zapping at a fountain causes it to overflow.
  - Zapping at a sink creates a fountain.
  - Zapping at oneself can cause you to be released by a monster.
- Zapping wands of growth and aqua bolt at the floor now works properly.
- Ochre jellies now properly drip with acid.
- Properly update carrying capacity display when increasing attributes via
  skill.
- Update display on time change.
- Fix Sokoban entrance livelog message.
- Prevent travel and run commands from taking the player over dangerous
  coatings.
- Pets mildly balk at stepping on mold.
- Remove randomization from pet handling training when pet kills monsters.
- Reduce scroll of control weather probability to zero.

# 1.5.0
## Dungeon
- Rotting corpses rot more slowly in cold levels.
- Fossils generate in the dungeon.
  - These are from dNetHack, with some changes to bring them in line
    with 3.7. Most notable are the following:
      - Fossils appear very frequently in the caveman quest.
      - Mimics sometimes mimic fossils.
      - Fossils do not become skeletal monsters when raised due to the
        current lack of templates.
## New Artifacts
- Chorister (Flamberge)
  - Can invoke to change its oprop.
  - Sings rumors upon wielding.
- Selenic Seat (Silver Saddle)
  - Provides cold resistance when carried.
  - Provides cold resistance and reflection to a steed it is applied to.
  - When put on a monster, advances that monster if it is not advanced.
- Horn of the Horde (Tooled Horn)
  - Summons a number of tame barbarians depending on the material of the
    horn. Barbarians will automatically attack any enemies regardless of
    level.
  - The number of barbarians summoned depends on the material the horn is
    made out of.
## New Objects
- Flamberge
## Misc
- Allow players to joust if in centuar or quadruped form.
- Monsters pursue pets more aggressively.
- Kicking a fountain sprays water across the floor.
- Rename and recolor acid blobs depending on potion of acid appearance.
- Potion of Honey enhancements:
  - Bears spawn peaceful when the player is coated in honey.
  - Honey vapors have a healing effect.
- Herbivorous monsters and players polymorphed into them can eat grass.
  - This makes herbivorous pets much easier to keep alive.
## Options
- Added dnh_enlightenment. This changes the attributes menu to a pick
  list, as used in dnethack. Should be helpful for the extremely
  lengthy statuses that can occur.
- Added coatstatus. Takes advantage of new terrainstatus option to
  display current coating on status line.

# 1.4.2
## Monsters
- Frostwurms are far more dangerous but only appear in snowy areas.
## New Monsters
- Orange Fungus
- Moldering Husk
  - Only appear in fungal biomes.
## Dungeon
- Ported Temple of Moloch (originally from SLASH'EM)
- Biomes now extend into branches.
## Races
- Different races have different favored and unfavored terrains. The
  bonus or penalty from these terrains depends on the player's alignment.
## Alignments
- Terrain Differences
  - Lawful: AC Bonus/Pentalty
  - Neutral: Energy Regen Bonus / Penalty
  - Chaotic: Speed Bonus/Penalty
## Options
- char_blurbs option displays explanations about character choices in the
  character selection dialog(curses only).

# 1.4.1
## Combat
- Combined several redundant weapon skills to prevent the skill list
  from becoming too long.
  - Morningstars are now covered by the mace skill.
  - Tridents are now covered by the spear skill.
  - Boomerangs, darts, and shuriken are all covered by the throwing
    weapons skill.
- Weapon damage has been rewritten.
  - Every weapon has two attributes: an accuracy attribute and
    damage attribute.
  - Increasing the attribute associated with accuracy will increase
    your to-hit bonus with that weapon.
  - Increasing the attribute associated with damage will increase
    the number of dice rolled when dealing damage with that weapon.
- Weapon skills have been altered significantly.
  - Weapon skills no longer provide a bonus to hit.
  - Basic weapon skill allows you to wield a weapon that uses that
    skill without spending a turn. Basic skill in bare-handed
    combat similarly allows you to go bare-handed without spending
    a turn.
  - Skilled weapon skill allows you to fully identify any weapon of
    that type simply by wielding it.
  - Expert weapon skill adds 1 side to the dice rolled with that weapon.
## Races
- Kobold Rewrite
  - Kobolds can now talk to monsters. Several players complained
    that being unable to talk to NPCs (particularly priests)
    was not fun. Kobolds are supposed to present a *fun* challenge,
    not an unfun one.
  - Giants have been added to the list of creatures hostile to kobolds.
  - Kobold wizards begin with aqua bolt instead of force bolt.
  - Many starting items for kobolds are now made of wood or bone.
  - Kobolds have a very rapid metabolism. Intrinsic properties time out
    much more quickly for them. This includes both positive intrinsics
    as well as negative ones, such as terminal illness. They also
    forget spells twice as quickly.
- Human
  - Human can advance any attribute skill to master instead of expert.
## Skills
- There is now a skill that corresponds to each attribute. Enhancing this
  skill increases this attribute by one point.
- In order to train these skills you must exercise that attribute. This
  replaces the previous exercise and abuse system for attributes.
- As a result, new ways have been added to exercise attributes.
## Roles
- Grapplers can now attack monsters they are currently grappling.
- Grapplers are treated as martial characters, improvin their kicks
  and unarmed strikes.
- Grapplers can use their finishing move to instantly kill stunned monsters,
  but only when they have full hit points.
## Dungeon
- Mild rewrite of Vlad's Tower.
## Objects
- New Oprops
  - Acidic
  - Hungry
  - Nulling
  - Briny
- Many adjustments to existing oprops.
- Potions weigh half as much.
- All objects can be destroyed by erosion, as in EvilHack.
- Tame monsters follow you more closely if you wield a shepherd's crook.
- Shepherd's crooks can be used for grappling as a grappling hook might be.
- You can transfer one wand's charges into another by rubbing the wands together.
  Warning: wands may explode.
- Monsters tend to spawn with potions instead of wands as offensive items.
- Invisible_material option to disable material color glyphs.
- Gemstone items can be made of different types of gems.
  - This does not modify the cost of the item.
- New Materials
  - Nightiron.
    - Generates very rarely.
    - -1 damage during the day, +3 at night.
    - Treated as iron for material hatred purposes.
  - Salt
    - Instantly destroyed by water.
    - +3 damage to slashing weapons.
    - Sears the flesh of mummies.
  - Bleakwood
    - Does not rot.
    - Very light and provides better AC than wood.
    - Appears frequently in graveyard levels.
    - Wooden items in bones files have a chance of becoming bleakwood.
## Monsters
- Some monsters are coded as climbers (YANI Archive #1700 by aosdict)
  and can climb out of pits easily.
- Some monsters can accidentally hit the ground when they miss, causing
  collateral damage.
- The open wounds spell can now cause bleeding.
- Monsters throw potions of hallucination, which can cause short-term
  hallucination.
- Change straw golems to scarecrows.
  - Scarecrows scare birds.
  - Players polymorphed into scarecrows cannot have their brains eaten.
- Many unique monsters have unique spell lists.
  - Vlad casts spells as a vampire mage and also has access to a unique
    spell: blood bind.
  - Demogorgon summons monsters from a unique list, and also has his
    own list containing some of the nastiest spells in the game.
  - The Chromatic Dragon and Ixoth summon monsters from a unique list
    containing dragons and reptiles.
- As in dnethack, summoned monsters disappear when their summoner is killed,
  and they do not drop items.
- Aleaxes appear with an identical inventory to the player. If the player
  does not have the amulet, all items are +0 and have no charges. If they
  do have the amulet? Watch out...
- Monsters may rarely spawn as advanced, with greatly increased levels.
## Weather System
- Weather and daytime visibility now only impacts first five floors of
  dungeon and outdoor levels.
## Coating System
- Added different types of fungal coatings.
## Miscelaneous
- Revert cost increase of enchantment scrolls.
- To-hit bonus of Luck changed to match 3.7.
## Resistance System
- Intrinsic or Extrinsic resistance = 50% damage.
- Intrinsic and Extrinsic resistance = Blocked.
- Being wet causes most sources of fire damage to deal only a single point
  of damage. The liquid evaporates after protecting you once.
- Being wet causes most sources of electricity to deal double damage, and
  prevents you from being immunee to shock. The liquid evaporates after
  one such instance of doubling damage.
## New Items
- Spellbook of Aqua Bolt
- Salt Crystal
- Pumpkin
- Jack-O-Lantern
- Salt Wand
- Dye
  - Dye is a rare type of tonic that can change the color of items.
  - Items will very rarely generate dyed.
  - Visual display of dye can be turned off via a config option.
- Tonic of Honey
  - Instead of being handled as a distinct coating, honey is now a
    bespoke potion.
## New Monsters
- Gray Fungus
  - Originally from SporkHack, but ported from EvilHack.
- Vampire Mage
  - Un-deferred.
  - Have access to a special spell list with many unique spells.
- Blood Imp
  - Distinct from appearances in other variants.
  - Necessitated changing imps and manes to gray.
## Traps
- Dipping items in potions on the floor now has additional feedback.
- Dipping amythest in floor booze turns it into floor fruit juice.
- Restored hazardous waste to its proper explosiveness.
- Bonfires can now cause hazardous waste to explode.
- Gas traps emit gas on delay, and the size of the cloud depends
  on the level of the dungeon.
- Demons recognize all traps in Gehennom.
- Implemented xNetHack's trap ammo patch. Code pulled from EvilHack.
- New trap: Spark trap.
  - Creates a bonfire on a several turn delay.
# Misc
- Added the Gem Alchemy patch from SLASH'EM. You can also dip gems
  into potions on the floor to do floor alchemy with them.
- Monsters are more interested in picking up all types of potions.

# 1.4
## Object Materials Patch
- This version of the object materials patch is pulled from
  EvilHack, meaning that the code was written by
  aosdict (copperwater), K2, saltwatterterrapin,
  and entrez. Please let me know if I'm forgetting anyone.
  I had to do an enormous amount of work to update it to
  play nicely with 3.7, and I probably still missed some
  things. There are a few differences from EvilHack:
    - Much of the searing code looks very different due
      to 3.7 changes to how silver hits are handled.
    - Runeswords are made of steel by default, thus
      cutting down the length of Stormbringer's un-ID'd
      description.
    - Grimtooth is made of iron, and Frost Brand is made
      of ice.
    - Orcs do not hate mithril. There is no basis for
      this, and I would rather make orcs distinct in
      different ways.
    - Sabers are made of silver by default.
    - Any object that is somehow converted to meat or
      vegetable matter can be eaten.
    - Figurines have randomized material types.
    - New option, implicit_material, to quash default materials.

## Artifacts
- Lucifer
  - Chaotic bone morningstar (does not fuzz).
  - +1d4 to-hit.
  - Against non-prone flying or floating monsters, does 1d20
    extra damage and automatically knocks them prone.
- Wrath of Sankis
  - Neutral golden pick axe (fuzzes)
  - +1d5 damage against dwarves.
  - Provides resistance to fire.
  - Bloodthirsty, like stormbringer.
  - When wielded, player constantly drips blood onto the floor.
- Acidfall
  - Similar to fire and frost brand, but corresponds to acid.
  - Can be invoked for temporary stoning resistance.
  - Originally from SpliceHack.
- Skullcrusher
  - Does 1d10 extra damage to any monster with a skull.
  - Destroys the helmet of any monster it strikes.
  - Originally from Slash'Em.
- Sympathy
  - Neutral intelligent quarterstaff (fuzzes)
  - +1d3 to-hit, +1d4 damage.
  - Whenever it is wielded or rubbed on an object, will change
    materials to match what it last touched.
- You may dual-wield fire and frost brand together.
- Unintelligent non-crossaligned artifacts do not resist being
  held second to another artifact. Based on YANI archive #845.
- Sunsword deals double damage at midday.

## Spells
- Force field
  - Creates a force field which blocks movement.
  - Level 4 escape spell.

## Monsters
- Lawful monsters that cast clerical spells create force
  fields around the player instead of summoning insects.
- Chaotic monsters that cast clerical spells cause random
  potions to rain on the player instead of summoning insects.
  It is important to note that this impacts Master Kaen.
- Unaligned priests use a random set of priest spells.
- Fixed randomly generated quest leaders not having
  their items.

## Races
- Elf
  - Elves are not used to meat. They take an alignment
    penalty and begin throwing up after eating any kind of
    meat.
- Gnome
  - Gnomes start the game at the top of the gnomish mines.
  - Gnomes have many new inventory substitutions.
  - Gnomes hunger more slowly.
  - Gnomish knights begin with saddled large dogs.

## Roles
- Barbarian
  - Barbarians begin with cram rations rather than food
    rations, potentially resulting in inventory substitutions.

## New Objects
- Gnomish Pointy Hat
  - Ported from dNetHack. Differences are as follows:
    - Pointy hats do not contain a candle.
    - Pointy hats grant a point of luck when worn by gnomish players.
- Scroll of Transmute Material
  - Transform an object's material to another random material.

## New Monsters
- Transmuter (R)
  - Originally from SpliceHack, but implemented in original form here.
  - Changes the material of items.
- Knight Watch (K)
  - Appears when robbing a shop at night, replacing standard keystone
    kops. They are more dangerous.
  - They also appear when a shop is robbed if the player is a knight.

## Objects
- New wand appearances: meat and leek.
- Eating a wand of death is instantly fatal.
- Figurines weigh much less.
- Nerf skulls and skull helms so they do not provide extrinsics.
- Switched from previous object harmonics system to a much more
  contemporary oprop system.
    - Oprops are not known unless the item is identified or probed.
    - Angels spawn with harmonic weapons.
    - When unknown, appear as "harmonic."
    - Creating excalibur does not remove the oprop.
- Rename wand of water to wand of aqua bolt.
- All characters can dual-wield weapons (badly).
- Breaking a wand of force creates a force field.
- Zapping a wand of growth at a tree will cause it to become
  fruitful again.
- Allow the player to use #name in order to name a potion cloud.

## Options
- implicit_material: quash default material names.
- shorten_buc: shortens full buc name to +/-.
- no_flipped_soko: stop sokoban levels from being flipped.
- koboldname: Default name of starting pet if it is a kobold.

## Dungeon Changes
- Every tree grows a specific kind of fruit.
- Looking at a tree now tells you what kind of fruit it grows.
  Tourists simply see trees, because they are not familiar with
  the local flora.
- Shopkeepers now lock their shops when the sun sets and unlock
  them when the sun rises.

## Conducts
- Conflictless: Never generated conflict (from xNetHack).
- Blessless: Never blessed an item with holy water.

## Misc
- Added some secret areas to the tutorial.
- Added many new ways to drip liquid or cause monsters to drip liquid.
- Indicate dripping on the status line.

# 1.3

## Coating System
- Improved descriptions for walls made of dirt and sand.
- Added several options related to coating display that can be altered
  via config file.
- Improved messaging around coatings in several instances.
- Frost no longer causes ice-esque slippage.
- Water damage causes empty bottles to fill with water (suggested by
  karafruit).
- You can dip things into acidic monsters that engulf you.
- Improved the names of harmonic weapon oprops.
- You can wish for specific harmonic oprops in wizard mode.

## Dungeon Changes
- Dungeon is generated in biomes. This replaces the previous system of
  gradually decreasing grass and increasing fungi.

## Misc
- Reverted changes to reflection from 1.0.
- New feedback for cracked and greasy mirrors. Cracked mirrors scare
  monsters more easily.
- Many additional options for config files.
  - obscure_role_obj_names is taken from dnethack.
- Ported xnethack's player orientation patch, based on some ancient
  Splice code I wrote.

## Monster Changes
- Monsters can gain water walking, jumping.
  From SpliceHack, code ported directly from Evil and updated to 3.7.
- Monsters can gain telepathy from items, as well as bonus strength
  and magical breathing.
- Kobolds have been altered to skew closer to their appearance in early
  editions of D&D as well as anime like Record of Lodoss War. This is
  to say that their doglike features have been emphasized.
- Water trolls have a generation probability of zero, allowing them
  to spawn in certain branches and biomes.
- Dust vorticies regenerate health incredibly quickly when on sand
  or dirt.
- Fire, steam, and ice vorticies can absorb nearby coatings to rapidly heal
  and occasionally level up.

## Item Changes
- Implemented the weapon size system, extremely similar to the one that
  exists in dnethack. The differences are as follows:
  - Weapons larger than the player's size are always two-handed. Weapons
    smaller than the player's size are always one-handed.
  - Weight modifications are less drastic.
  - implicit_medium is a config option that allows control over whether
    "medium" is omitted from sized item descriptions. Defaults to true.
- Revert changes to scrolls of enchant weapon.
  - This change was undercooked and damaged game balance significantly.
- Throwing or hitting monsters with lanterns or lamps can cause oil to
  splatter everywhere. If the object is lit and nonmagical, the oil
  can occasionally catch on fire.
- Dipping a unicorn horn into hazardous waste will purify it.

## New Monsters
- Killer Coins
  - These are from SLASH'EM, but have been substantially modified here,
    because monsters should present interesting problems and ideas.
  - Different size piles of killer coins have been renamed.
  - When killed, killer coins explode into gold pieces, showering the
    area with coins. As a side effect, any death drops are also scattered.
  - Coins are additionally immune to stoning, have a weight, and can
    be rarely generated when polypiling gold.
- Phantom Fungus
  - Originally from dnethack. Identical here, with the exception that
    they do not generate except in fungal biomes, and their AC is
    lower.
- Goat
  - Originally appears in Slash'EM. Identical here, but only spawn
    in woodlands and are also metalivorous (because they eat tin cans).
  - Have variant male and female names.
- Sand Golem
- Spectre
  - Ported from EvilHack, but originally from SpliceHack.

## New Objects
- Resizing Kit
  - As in dnethack, it can be used to resize objects. Unlike dnethack, it
    offers more granular control over object size. Objects can be one
    size larger, one size smaller, or the same size as the player's
    current form. In addition, any object where size is a factor can
    be resized.
- Snowball
  - Can be obtained through some creative application of commands.

## Pets
- Allow the player to issue granular orders to their pets, directing
  them on how who to attack, whether to pick up items, and more.
- New skill: Leadership. Determines what kind of orders you can issue to
  pets.
- Maximum number of pets is now one third charisma. The code here is
  inhereted from EvilHack and dNetHack, but is more efficient. It also has
  a side effect of excess pets untaming one at a time, rather than all at
  once, so massive bursts of pets can still be semi-viable.
- Also from dnethack, skill in leadership increases pet follow distance.
- Orders can be issued by chatting with a pet or by using #order.

## Races
- New Race: Kobold
  - Although kobolds are playable in Grunt and SlashTHEM, their appearance
    here is distinct.
  - Kobolds are a challenge race, with overall poor ability scores. They
    always start with a kobold companion. Tame kobolds will never betray
    a kobold player.
  - Kobolds start with poison resistance, and like orcs they may eat
    tripe rations without penalty. They are of small size.
  - Kobolds can only talk to dogs and other kobolds, but have a chance of
    taming canines when talking to them.

## Roles
- Jumping is now the grappler special spell.

## Weather System
- First weather change takes much longer.
- First incoming weather system can no longer be a tornado.

# 1.2

## Dungeon Changes
- New minetown variants: Zootown and Lavender Town.
  - Lavender Town originates with me in Splice. I fixed a few issues
    with this one and also added a bit of variance to it.
  - Zootown is from Spork, modified by K2 for EvilHack, then ported
    to Lua by me in Splice.
- Bazaar Town has a 10% chance of generating as a cold level
  filled with frost.
- Swamps generate with mud in addition to fungus. This impacts
  juiblex's level.
- The Castle has increased variance from game to game. The following
  effects are possible:
  - Front of the castle has walls partially replaced by iron bars.
  - A storeroom contains potions.
  - Mimics mimic chests in some towers (idea from RGRN).
  - Surrounded by swamp instead of maze.
  - Monster and terrain variance based on temperature.
- Birds, rather than zombies, can appear in the castle courtyard.
- Castle maze extends closer to the backdoor of the castle.
- Add xNetHack's oracle level variants.

## Traps
- Sleeping gas traps actually create clouds of sleep gas.
- Sleeping gas traps in Gehennom may emit other types of gas.

## Items
- Winter Hat
  - Worn by mercenaries such as soldiers when generated on a
    level that is cold.

# 1.1

## Commands
- Add the #shout command. Present in many variants, but this uses
  the 3.7-compatible code written by aosdict/Phol En Wodan.

## Harmony System
- Complete rework of the harmony system.
  - Harmonic weapons now work differently depending on the type
    of harmony. Full details about this system can be found
    in doc/variantprops.md.
- Made harmonic objects rarer.
- Harmonic objects do not need to be identified to determine
  what they harmonize with.
- Dangerous monsters have a chance to spawn with harmonic objects
  related to their abilities.
- Reading a scroll of enchant armor while wearing a skull
  corresponding to a monster now not only transforms the skull
  into a skull helm, but harmonizes that helm with the monster's
  associated harmonies.
- Remove obscure ordering system for determining whether a harmony
  is active.
- Disable monster double damage harmonization while reworking
  the system to be more interesting.

## Monsters
- Slightly increase chance of random spawns of unique monsters.
- Yellow dragons leave behind a trail of acid.
- More types of monsters spread fire when they move.
- Monsters can spawn with and throw potions of hazardous waste.
- Monsters can intentionally throw potions to trigger alchemical
  blasts.
- Monsters can seek out and put on eyewear.
- Monsters can wear amulets of change in order to change genders.
- Monsters that hatch from eggs are considered to be babies, and
  their names reflect this. This has no impact on gameplay.
- Implemented the monster max HP changes from xNetHack (originally
  from EvilHack, by way of SporkHack).
- Monsters considered "roguish" can spawn with poisoned items or
  potions of sickness.
- Monsters can dip items into potions.
- Ported EvilHack and Spork's covetous monster behavior tweaks.
- Ported EvilHack's ability for monsters to break boulders.
- Made some fixes to defsym.h to clarify monsters.
- Reduced nightcrust light emission range.
- Water elementals soak enemies with water on hit.
- Greater variance in the weapons that monsters spawn with.
- Crimson deaths create a massive cloud of bloody mist upon death.
- Change name of wargs to dire wolves.

## New Monsters
- Salt Golem
- Mustelid
- Giant Mustelid

## Unique Monsters
- Many new unique monsters.
- The deferred Goblin King boss is now a potential unique
  monster spawn.

## Objects
- Dented pots have been renamed to Yendorian Bascinets.
- Add in some additional helmet and cloak appearances to be
  shuffled into the existing ones.
- Yellow dragon scales and yellow dragon scale mail cause you
  to leave behind a trail of acid.
- Wands of polymorph leave behind random potion coatings when
  zapped and remove all existing coatings.
- Wands of cancellation cancel potion coatings.
- Wands of make invisible change existing potion coatings into
  potions of invisibility.
- Lower damage and raise volatility of potions of hazardous
  waste.
- Allow acid spilled by acid beams to alchemize.
- Tools can become eroded.
- All blades are considered poisonable.
- All players recognize water.
- Added ice as a material, which is used for icicles and for a
  new randomized wand appearance. It can both shatter and be
  melted, making it extremely delicate.
- Significantly increased wand of teleportation rarity.

### New Objects
- Bestiary
  - Reading it allows the player to learn information about
    a monster, so that they can fully view that monster's
    stats when using the farlook command.
- Scroll of Control Weather
  - Blessed: Direct control over the current weather.
  - Uncursed: Swaps current weather from rain to shine.
  - Cursed: Causes bizarre inclement weather.
  - Confused and not cursed: Summons a tame tornado.
- Scroll of Maze
  - Allows you to send a monster to a randomly generated maze.
    This does not affect Riders, but it bypasses all forms of
    magic resistance.
- Mirrored Glasses
  - Provide reflection.
- Tinker Goggles
  - Block flash effects, as sunglasses do.
  - Protects from alchemic blasts when performing alchemy.
- Skeleton
  - Found on the ground of the dungeon, and occasionally
    created through other situations, such as by zapping
    a wand of death or being struck by lightning.s
- Banana Peel
  - Replaces bolas.
- Acoustic Guitar
  - Tonal instrument.
- Electric Guitar
  - Fires bolts of electricity, as a fire or frost horn would.
- Wand of water
  - Does damage as a wand of striking, but cannot be resisted.
  - Coats things in water.
- Potion of teleportitis
  - Non-cursed potions teleport the drinker.
  - Gas released from the potion teleports those that breathe it.

## Floor Coating System
- Added frost and mud as a floor coatings.
  - Frost causes those walking over it to slip, as walking over ice.
  - Mud costs additional movement points to move through. Additionally,
    many monsters can hide themselves in the mud in order to ambush
    the player.
- Floor coatings can be added in level generation lua. Maps
  have been updated to reflect this.
- Allow blood golems to be created while polypiling.
- Remove cockatrice blood once it petrifies something.
- Only healers recognize the origin of pools of blood.
- Monsters and players can now drip with potions, spreading them
  across the level. You stop dripping after a short time, but can
  hasten the process using a towel.
- You can #tip potions onto yourself to douse yourself in a liquid.
- You can clean liquids off yourself by using #wipe.
- Towels can now be used to wipe the floor by engraving with them, rather
  than by using #rub.
- New messages for hurtling across coatings.
- Fire traps now evaporate potion puddles.
- Drain life destroys fungal and grass coatings.
- Can now use #name to name potions on the floor.

## Dungeon Changes
- Allow fountains to become frozen. Frozen fountains cannot be
  dipped into or quaffed from.
- New special room: Laboratory
- Fixed many special rooms having grass inside.

## GUI
- Farlook a monster with (:) to see a summary of a monster's stats,
  including attacks and harmonies.
- Examining an item in one's inventory allows one to view the item's
  stats.
- You can learn more about monsters' attacks by getting hit by them,
  chatting with them, using a stethoscope, or a wand of probing.
- Default to 3 status lines.
- Add code to windowports to support botl handling of many more statuses.
- Switch riding to opt_in on botl and being held to opt_out.

## Roles and Races
- Rewrote the wrestler role entirely.
  - Wrestlers are now known as grapplers.
  - Attacking a monster as a grappler now initiates a grap instead of an attack.
  - The direction one moves while holding a grabbed monster determines the kind
    of attack one performs against it.
  - Using #grapple while holding a monster releases that monster instead of
    executing a special move.

## Skills
- New Skill: Improvised Weaponry
  - Improvised weaponry allows players to improve their to-hit with
    abnormally wielded objects.
  - Grappler damage for improvised weapons caps at 1d20 instead of 1d6.

## Misc
- Bonfires no longer block sight.
- Potions destroyed in chests now splatter everywhere and create clouds of
  gas.
- Potion vapors are tracked and displayed as poison gas and mist would be,
  and can impact both players and monsters in new ways.
- Trapped chests that create gas clouds actually create clouds of gas.

# 1.0

## Artifacts

### Type Randomization
- Many artifacts have semi-randomized object types.
  - The randomized object type must have a similar damage
    type to the original type of the artifact. For example,
    Sunsword cannot be a mace.
  - The brands are always the same type.

## Commands

### \#grapple: Grapple a monster
- Grappling a monster holds that monster in place.
- Trains the grappling skill, which allows you to escape
  and execute grabs more easily.
- Use special techniques by using #grapple when you are
  already grappling an opponent.

### \#trip: Trip a monster.
- Tripping traditionally uses one's lower body, but polearms,
  whips, and flails can be used to trip as well.
- Being tripped puts one into a downed state. Until one moves
  to a different location, AC and to-hit are reduced.
- While in a prone state, all harmonic bonuses are negated. This
  applies to both players and monsters.

### \#taunt: Taunt nearby monsters.
- Wastes a few turns and wakes up nearby monsters.
- A custom taunt can be defined in the options file. Custom taunts
  are prepended by the word "You" when used in game.

### \#twoweapon
- can be used to attack with both ends of a double-headed
  weapon, such as a quarterstaff, two-bladed sword, or dual axe.

## Floor Coating System
- Room floors can be dirt or stone. 
- Floors can be coated with various substances, such as potions, grass,
  blood, and more.
- These coatings interface with the harmony system.
- All of these coatings can be interacted with in various ways, to
  various effects. Have fun!

## Day-Night Cycle
- Exactly what it sounds like! Watch your vision wax and
  wane over time!

## GUI
- MC is displayed on the status line as a percentage.

## Harmony System
- Most monsters harmonize on a specific type of terrain. While
  harmonizing, a monster deals double damage.
- Harmonic weapons and armor provide massive bonuses while standing
  on terrain that they harmonize with.
  - Armor grants 3 bonus points of AC while harmonized.
  - Weapons deal double damage when harmonized.

## Monsters

### General
- Dogs and large dogs now have breed names attached to their names.
- YANI from Riker on the YANI Archive: Werecreatures that transform
  out of sight are disguised as standard creatures of their type.
- Horses and ponies have altered names.
- Tigers are orange.
- Monsters can grapple and trip the player.
- Bats and vampires only spawn at night.
- Renamed mordor orcs to fen orcs and uruk-hai to fell orcs.

### Unique Monsters
- Dispater uses the trickster monster spell list, making him likely
  to both disguise himself and summon illusory duplicates.
- Orcus uses the undead monster spell list identical to the one used
  by liches.
- In the course of dungeon exploration, one may encounter unique monsters.
  Further details about these monsters are detailed in uniquefixes.txt.

### Mounts
- The following monster classes are now valid mounts: f, d
- Many monsters now do not spawn in Gehennom.

### Monster Spells
- Different monsters have different spell lists.
- Many existing spells take advantage of the floor coating system.
- Cure self now heals additional hp for high-level monsters.
- See variantspells.md for a full list of new spells.

### New Monsters
- 20 new monsters.
- See variantmonsters.md for a full list of these monsters and mild
  spoilers.

## Monster AI

### General
- Incorporated Slash'Em's traitor system, but updated to 3.7.
- Monsters will slather items with cans of grease if the player is
  polymorphed into a relevant form.

### Pathfinding
- Some monsters will avoid following the player into chokepoints.
- Monsters will only flee from the player if they could conceivably
  outrun them.
- Monsters do not track the player across the entire level, as in
  vanilla.

## New Role: Wrestler
- Use your special wrestling moves and the #grapple command to
  obtain the amulet!

## Objects

### General
- Renamed Scroll of Genocide to Scroll of Erasure.
- Renamed large shield to kite shield and small shield
  to roundshield.
- Quarterstaves can be wielded in dual weapon mode.
- Potions leave behind empty bottles when drunk. These bottles
  can be refilled with water at fountains, sinks, and other
  locations.
- Potions of water are considered inert and do not polymorph.
- Potions of holy water deal much more damage to demons.
- Bags have distinct appearances.
- Non-stacking weapons, armor, and weapon-tools have their
  weight mildly fuzzed.
- All gems shatter when thrown, regardless of their material.
  This opens up an additional route for getting glass onto
  the floor.

### Armor
- MC: Chance of cancelling a special effect.
  - Every piece of armor adds some amount of magic cancellation.
  - Maxes out at 90%.
  - Each point of enchantment reduces the MC of that piece of equipment by 1%.

### Weapons
- Some weapons are "finesse weapons." To-hit bonuses with
  finesse weapons are determined based on strength or
  dexterity, whichever is higher.
- Some weapons have a speed bonus or a speed penalty.
  - Generally, orc weapons are faster, elven weapons deal more damage,
    and dwarvish weapons deal more damage but are slower.

### New Objects
- Wand of Fecundity
  - Causes grass to grow when zapped.
  - Zapped monsters grow up.
  - Zapped eggs instantly start hatching.
- Skull
  - Derived from a monster.
- Skull Helm
  - Can be obtained by using a non-cursed scroll of enchant armor
    to enchant a worn skull.
  - Provide the same type of resistances possessed by the original
    monster. 
- Potion of blood
  - Function similarly to potions of blood from dnethack, although
    the implementation is different.
- Sunglasses
  - Provide protection against flash-based blindness.
- Shepherd's Crook
  - Similar to a quarterstaff.
  - Can be used for tripping purposes.
  - Can be wielded in dual mode.
- Bolas
  - Thrown weapon.
  - Players struck by a bolas are made prone.
- Heater Shield
- Two-Bladed Sword
- Dual Axe

### Locks and Picks
- Unlocking tools now stack.
- Unlocking tools have a small chance of being destroyed upon use.
  The chance is dependent upon the type of unlocking tool.

### General
- Roles are not restricted by race, with the exception of
  tourists (always human).

### Knights
- Knights receive a different mount depending on race.
  Orcs: Warg
  Elves: Jaguar

## System Changes

### Attributes
- Dexterity contributes to AC.
- Strength is normally the sole contributor to to-hit.

### Reflection
- Reflection does not reflect rays directly back at
  the one that fired them. Instead, the rays bounce off at a ninety degree
  angle. As a consequence, reflection no longer instantly kills Medusa.

### To-Hit Changes
- As in dNetHack, d(1, Luck) is added to your to-hit instead
  of Luck.
- New To-Hit bonuses: Restricted: -2 Unskilled: 0 Basic: +1 Skilled: +2
  Expert +3
- New Damage bonuses: Restricted: -2 Unskilled: 0 Basic: +1 Skilled: +2
  Expert: +3

### Misc
- Ported Hardfought's HTML Dumps and other tweaks.
- Ported xNetHack's invweight patch. Thanks to aosdict.
- Ported NetHack4's altar identification of items in bags. The code
  is pulled from dNetHack, but is likely identical to NetHack4's.
- Ported DynaHack's Enhanced Enhance menu. Code is pulled from
  some SpliceHack-Rewrite code I wrote a long time ago.

## Weather System
- Experience wind, rain, hail, and more.
- Weather changes dynamically over time, and may impact the gameplay
  in various ways.