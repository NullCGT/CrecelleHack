/* $NHDT-Header: NetHack 5.0 potion.c 2026/06/20_22:26:43 NetHack-5.0:1.290 $ */
/* Copyright (c) Stichting Mathematisch Centrum, Amsterdam, 1985. */
/*-Copyright (c) Robert Patrick Rankin, 2013. */
/* NetHack may be freely redistributed.  See license for details. */

#include "hack.h"

staticfn long itimeout(long);
staticfn long itimeout_incr(long, int);
staticfn void ghost_from_bottle(void);
staticfn int drink_ok(struct obj *);
staticfn void peffect_restore_ability(struct obj *);
staticfn void peffect_hallucination(struct obj *);
staticfn void peffect_blood(struct obj *);
staticfn void peffect_honey(struct obj *);
staticfn void peffect_dye(struct obj *);
staticfn void peffect_water(struct obj *);
staticfn void peffect_booze(struct obj *);
staticfn void peffect_enlightenment(struct obj *);
staticfn void peffect_invisibility(struct obj *);
staticfn void peffect_see_invisible(struct obj *);
staticfn void peffect_paralysis(struct obj *);
staticfn void peffect_sleeping(struct obj *);
staticfn int peffect_monster_detection(struct obj *);
staticfn int peffect_object_detection(struct obj *);
staticfn void peffect_sickness(struct obj *);
staticfn void peffect_confusion(struct obj *);
staticfn void peffect_gain_ability(struct obj *);
staticfn void peffect_speed(struct obj *);
staticfn void peffect_blindness(struct obj *);
staticfn void peffect_teleportitis(struct obj *);
staticfn void peffect_gain_level(struct obj *);
staticfn void peffect_healing(struct obj *);
staticfn void peffect_extra_healing(struct obj *);
staticfn void peffect_full_healing(struct obj *);
staticfn void peffect_levitation(struct obj *);
staticfn void peffect_gain_energy(struct obj *);
staticfn void peffect_oil(struct obj *);
staticfn void peffect_acid(struct obj *);
staticfn void peffect_polymorph(struct obj *);
staticfn void peffect_waste(struct obj *);
staticfn void peffect_alkahest(struct obj *);
staticfn boolean H2Opotion_dip(struct obj *, struct obj *, boolean,
                             const char *);
staticfn short mixtype(struct obj *, struct obj *);
staticfn int dip_ok(struct obj *);
staticfn int dip_hands_ok(struct obj *);
staticfn void hold_potion(struct obj *, const char *, const char *,
                        const char *);
staticfn void poof(struct obj *);
staticfn boolean dip_potion_explosion(struct obj *, int);
staticfn int potion_dip(struct obj *obj, struct obj *potion);
staticfn short mix_gem(struct obj *o1);


#define COAT(id, nam, adj, val) { nam, adj, val }
struct floor_coating all_coatings[] = { COAT_LIST };
#undef COAT
#undef COAT_LIST

/* used to indicate whether quaff or dip has skipped an opportunity to
   use a fountain or such, in order to vary the feedback if hero lacks
   any potions [reinitialized every time it's used so does not need to
   be placed in struct instance_globals gd] */
static int drink_ok_extra = 0;

/* force `val' to be within valid range for intrinsic timeout value */
staticfn long
itimeout(long val)
{
    if (val >= TIMEOUT)
        val = TIMEOUT;
    else if (val < 1L)
        val = 0L;

    return val;
}

/* increment `old' by `incr' and force result to be valid intrinsic timeout */
staticfn long
itimeout_incr(long old, int incr)
{
    return itimeout((old & TIMEOUT) + (long) incr);
}

/* set the timeout field of intrinsic `which' */
void
set_itimeout(long *which, long val)
{
    *which &= ~TIMEOUT;
    *which |= itimeout(val);
}

/* increment the timeout field of intrinsic `which' */
void
incr_itimeout(long *which, int incr)
{
    set_itimeout(which, itimeout_incr(*which, incr));
}

void
make_confused(long xtime, boolean talk)
{
    long old = HConfusion;

    if (Unaware)
        talk = FALSE;

    if (!xtime && old) {
        if (talk)
            You_feel("less %s now.", Hallucination ? "trippy" : "confused");
    }
    if (xtime && !old && Race_if(PM_DWARF)) {
        (void) handle_tip(TIP_DWARF_CONFUSION);
        You("go berserk!");
    }
    if ((xtime && !old) || (!xtime && old))
        disp.botl = TRUE;

    set_itimeout(&HConfusion, xtime);
}

void
make_stunned(long xtime, boolean talk)
{
    long old = HStun;

    if (Unaware)
        talk = FALSE;

    if (!xtime && old) {
        if (talk)
            You_feel("%s now.",
                     Hallucination ? "less wobbly" : "a bit steadier");
    }
    if (xtime && !old) {
        if (talk) {
            if (u.usteed)
                You("wobble in the saddle.");
            else
                You("%s...", stagger(gy.youmonst.data, "stagger"));
        }
    }
    if ((!xtime && old) || (xtime && !old))
        disp.botl = TRUE;

    set_itimeout(&HStun, xtime);
}

/* Sick is overloaded with both fatal illness and food poisoning (via
   u.usick_type bit mask), but delayed killer can only support one or
   the other at a time.  They should become separate intrinsics.... */
void
make_sick(long xtime,
          const char *cause, /* sickness cause */
          boolean talk,
          int type)
{
    struct kinfo *kptr;
    long old = Sick;

#if 0   /* tell player even if hero is unconscious */
    if (Unaware)
        talk = FALSE;
#endif
    if (xtime > 0L) {
        if (Sick_resistance)
            return;
        if (!old) {
            /* newly sick */
            You_feel("deathly sick.");
        } else {
            /* already sick */
            if (talk)
                You_feel("%s worse.", xtime <= Sick / 2L ? "much" : "even");
        }
        set_itimeout(&Sick, xtime);
        u.usick_type |= type;
        disp.botl = TRUE;
    } else if (old && (type & u.usick_type)) {
        /* was sick, now not */
        u.usick_type &= ~type;
        if (u.usick_type) { /* only partly cured */
            if (talk)
                You_feel("somewhat better.");
            set_itimeout(&Sick, Sick * 2); /* approximation */
        } else {
            if (talk)
                You_feel("cured.  What a relief!");
            Sick = 0L; /* set_itimeout(&Sick, 0L) */
        }
        disp.botl = TRUE;
    }

    kptr = find_delayed_killer(SICK);
    if (Sick) {
        exercise(A_CON, FALSE);
        /* setting delayed_killer used to be unconditional, but that's
           not right when make_sick(0) is called to cure food poisoning
           if hero was also fatally ill; this is only approximate */
        if (xtime || !old || !kptr) {
            int kpfx = ((cause && !strcmp(cause, "#wizintrinsic"))
                        ? KILLED_BY : KILLED_BY_AN);

            delayed_killer(SICK, kpfx, cause);
        }
    } else
        dealloc_killer(kptr);
}

void
make_slimed(long xtime, const char *msg)
{
    long old = Slimed;

#if 0   /* tell player even if hero is unconscious */
    if (Unaware)
        msg = 0;
#endif
    set_itimeout(&Slimed, xtime);
    if ((xtime != 0L) ^ (old != 0L)) {
        disp.botl = TRUE;
        if (msg)
            pline("%s", msg);
    }
    if (!Slimed) {
        dealloc_killer(find_delayed_killer(SLIMED));
        /* fake appearance is set late in turn-to-slime countdown */
        if (U_AP_TYPE == M_AP_MONSTER
            && gy.youmonst.mappearance == PM_GREEN_SLIME) {
            gy.youmonst.m_ap_type = M_AP_NOTHING;
            gy.youmonst.mappearance = 0;
        }
    }
}

/* start or stop petrification */
void
make_stoned(long xtime, const char *msg, int killedby, const char *killername)
{
    long old = Stoned;

#if 0   /* tell player even if hero is unconscious */
    if (Unaware)
        msg = 0;
#endif
    set_itimeout(&Stoned, xtime);
    if ((xtime != 0L) ^ (old != 0L)) {
        disp.botl = TRUE;
        if (msg)
            pline("%s", msg);
    }
    if (!Stoned)
        dealloc_killer(find_delayed_killer(STONED));
    else if (!old)
        delayed_killer(STONED, killedby, killername);
}

void
make_vomiting(long xtime, boolean talk)
{
    long old = Vomiting;

    if (Unaware)
        talk = FALSE;

    set_itimeout(&Vomiting, xtime);
    disp.botl = TRUE;
    if (!xtime && old)
        if (talk)
            You_feel("much less nauseated now.");
}

static const char vismsg[] = "vision seems to %s for a moment but is %s now.";
static const char eyemsg[] = "%s momentarily %s.";

void
make_blinded(long xtime, boolean talk)
{
    long old = BlindedTimeout;
    boolean u_could_see, can_see_now;
    const char *eyes;

    /* we probe ahead in case the Eyes of the Overworld
       are or will be overriding blindness */
    u_could_see = !Blind;
    set_itimeout(&HBlinded, xtime ? 1L : 0L);
    can_see_now = !Blind;
    set_itimeout(&HBlinded, old);

    if (Unaware)
        talk = FALSE;

    if (can_see_now && !u_could_see) { /* regaining sight */
        if (talk) {
            if (Hallucination)
                pline("Far out!  Everything is all cosmic again!");
            else
                You("can see again.");
        }
    } else if (old && !xtime) {
        /* clearing temporary blindness without toggling blindness */
        if (talk) {
            if (!haseyes(gy.youmonst.data) || PermaBlind) {
                strange_feeling((struct obj *) 0, (char *) 0);
            } else if (Blindfolded) {
                eyes = body_part(EYE);
                if (eyecount(gy.youmonst.data) != 1)
                    eyes = makeplural(eyes);
                Your(eyemsg, eyes, vtense(eyes, "itch"));
            } else { /* Eyes of the Overworld */
                Your(vismsg, "brighten", Hallucination ? "sadder" : "normal");
            }
        }
    }

    if (u_could_see && !can_see_now) { /* losing sight */
        if (talk) {
            if (Hallucination)
                pline("Oh, bummer!  Everything is dark!  Help!");
            else
                pline("A cloud of darkness falls upon you.");
        }
        /* Before the hero goes blind, set the ball&chain variables. */
        if (Punished)
            set_bc(0);
    } else if (!old && xtime) {
        /* setting temporary blindness without toggling blindness */
        if (talk) {
            if (!haseyes(gy.youmonst.data) || PermaBlind) {
                strange_feeling((struct obj *) 0, (char *) 0);
            } else if (Blindfolded) {
                eyes = body_part(EYE);
                if (eyecount(gy.youmonst.data) != 1)
                    eyes = makeplural(eyes);
                Your(eyemsg, eyes, vtense(eyes, "twitch"));
            } else { /* Eyes of the Overworld */
                Your(vismsg, "dim", Hallucination ? "happier" : "normal");
            }
        }
    }

    set_itimeout(&HBlinded, xtime);

    if (u_could_see ^ can_see_now) { /* one or the other but not both */
        toggle_blindness();
    }
}

/* blindness has just started or just ended--caller enforces that;
   called by Blindf_on(), Blindf_off(), and make_blinded() */
void
toggle_blindness(void)
{
    boolean Stinging = (uwep && (EWarn_of_mon & W_WEP) != 0L);

    /* blindness has just been toggled */
    disp.botl = TRUE; /* status conditions need update */
    gv.vision_full_recalc = 1; /* vision has changed */
    /* this vision recalculation used to be deferred until moveloop(),
       but that made it possible for vision irregularities to occur
       (cited case was force bolt hitting an adjacent potion of blindness
       and then a secret door; hero was blinded by vapors but then got the
       message "a door appears in the wall" because wall spot was IN_SIGHT) */
    vision_recalc(0);
    if (Blind_telepat || Infravision || Stinging)
        see_monsters(); /* also counts EWarn_of_mon monsters */
    /*
     * Avoid either of the sequences
     * "Sting starts glowing", [become blind], "Sting stops quivering" or
     * "Sting starts quivering", [regain sight], "Sting stops glowing"
     * by giving "Sting is quivering" when becoming blind or
     * "Sting is glowing" when regaining sight so that the eventual
     * "stops" message matches the most recent "Sting is ..." one.
     */
    if (Stinging)
        Sting_effects(-1);
    /* update dknown flag for inventory picked up while blind */
    if (!Blind)
        learn_unseen_invent();
}

DISABLE_WARNING_FORMAT_NONLITERAL

boolean
make_hallucinated(
    long xtime,   /* nonzero if this is an attempt to turn on hallucination */
    boolean talk,
    long mask)    /* nonzero if resistance status should change by mask */
{
    long old = HHallucination;
    boolean changed = 0;
    const char *message, *verb;

    if (Unaware)
        talk = FALSE;

    message = (!xtime) ? "Everything %s SO boring now."
                       : "Oh wow!  Everything %s so cosmic!";
    verb = (!Blind) ? "looks" : "feels";

    if (mask) {
        if (HHallucination)
            changed = TRUE;

        if (!xtime)
            EHalluc_resistance |= mask;
        else
            EHalluc_resistance &= ~mask;
    } else {
        if (!EHalluc_resistance && (!!HHallucination != !!xtime))
            changed = TRUE;
        set_itimeout(&HHallucination, xtime);

        /* clearing temporary hallucination without toggling vision */
        if (!changed && !HHallucination && old && talk) {
            if (!haseyes(gy.youmonst.data)) {
                strange_feeling((struct obj *) 0, (char *) 0);
            } else if (Blind) {
                const char *eyes = body_part(EYE);

                if (eyecount(gy.youmonst.data) != 1)
                    eyes = makeplural(eyes);
                Your(eyemsg, eyes, vtense(eyes, "itch"));
            } else { /* Grayswandir */
                Your(vismsg, "flatten", "normal");
            }
        }
    }

    if (changed) {
        /* in case we're mimicking an orange (hallucinatory form
           of mimicking gold) update the mimicking's-over message */
        if (!Hallucination)
            eatmupdate();

        if (u.uswallow) {
            swallowed(0); /* redraw swallow display */
        } else {
            /* The see_* routines should be called *before* the pline. */
            see_monsters();
            see_objects();
            see_traps();
            docrt();
        }

        /* for perm_inv and anything similar
        (eg. Qt windowport's equipped items display) */
        update_inventory();

        disp.botl = TRUE;
        if (talk)
            pline(message, verb);
    }
    return changed;
}

RESTORE_WARNING_FORMAT_NONLITERAL

void
make_dripping(long xtime, int otyp, int pm)
{
    if (otyp == POT_BLOOD) {
        if (!pm || pm == NON_PM)
            pm = PM_HUMAN;
        otyp = -1 * pm;
    }
    set_itimeout(&HDripping, xtime);
    u.udriptype = otyp;
}

void
make_mdripping(struct monst *mtmp, int otyp)
{
    mtmp->mdripping = 1;
    mtmp->mdriptype = otyp;
}

void
make_deaf(long xtime, boolean talk)
{
    long old = HDeaf;

    if (Unaware)
        talk = FALSE;

    set_itimeout(&HDeaf, xtime);
    if ((xtime != 0L) ^ (old != 0L)) {
        disp.botl = TRUE;
        if (talk)
            You(old && !Deaf ? "can hear again."
                             : "are unable to hear anything.");
    }
}

/* set or clear "slippery fingers" */
void
make_glib(int xtime)
{
    disp.botl |= (!Glib ^ !!xtime);
    set_itimeout(&Glib, xtime);
    /* may change "(being worn)" to "(being worn; slippery)" or vice versa */
    if (uarmg)
        update_inventory();
}

void
self_invis_message(void)
{
    pline("%s %s.",
          Hallucination ? "Far out, man!  You"
                        : "Gee!  All of a sudden, you",
          See_invisible ? "can see right through yourself"
                        : "can't see yourself");
}

staticfn void
ghost_from_bottle(void)
{
    struct monst *mtmp = makemon(&mons[PM_GHOST], u.ux, u.uy, MM_NOMSG);

    if (!mtmp) {
        pline("This bottle turns out to be empty.");
        return;
    }
    if (Blind) {
        pline("As you open the bottle, %s emerges.", something);
        return;
    }
    pline("As you open the bottle, an enormous %s emerges!",
          Hallucination ? rndmonnam(NULL) : (const char *) "ghost");
    if (flags.verbose)
        You("are frightened to death, and unable to move.");
    nomul(-3);
    gm.multi_reason = "being frightened to death";
    gn.nomovemsg = "You regain your composure.";
}

/* getobj callback for object to drink from, which also does double duty as
   the callback for dipping into (both just allow potions). */
staticfn int
drink_ok(struct obj *obj)
{
    /* getobj()'s callback to test whether hands/self is a valid "item" to
       pick is used here to communicate the fact that player has already
       passed up an opportunity to perform the action (drink or dip) on a
       non-inventory dungeon feature, so if there are no potions in invent
       the message will be "you have nothing /else/ to {drink | dip into}";
       if player used 'm' prefix to bypass dungeon features, drink_ok_extra
       will be 0 and the potential "else" will be omitted */
    if (!obj)
        return drink_ok_extra ? GETOBJ_EXCLUDE_NONINVENT : GETOBJ_EXCLUDE;

    if (obj->oclass == POTION_CLASS)
        return GETOBJ_SUGGEST;

    return GETOBJ_EXCLUDE;
}

/* "Quaffing is like drinking, except you spill more." - Terry Pratchett */
/* the #quaff command */
int
dodrink(void)
{
    struct obj *otmp;

    if (Strangled) {
        pline("If you can't breathe air, how can you drink liquid?");
        return ECMD_OK;
    }

    drink_ok_extra = 0;
    /* preceding 'q'/#quaff with 'm' skips the possibility of drinking
       from fountains, sinks, and surrounding water plus the prompting
       which those entail; optional for interactive use, essential for
       context-sensitive inventory item action 'quaff' */
    if (!iflags.menu_requested) {
        /* Is there a fountain to drink from here? */
        if (IS_FOUNTAIN(levl[u.ux][u.uy].typ)
            /* not as low as floor level but similar restrictions apply */
            && can_reach_floor(FALSE)) {
            if (y_n("Drink from the fountain?") == 'y') {
                drinkfountain();
                return ECMD_TIME;
            }
            ++drink_ok_extra;
        }
        /* Or a kitchen sink? */
        if (IS_SINK(levl[u.ux][u.uy].typ)
            /* not as low as floor level but similar restrictions apply */
            && can_reach_floor(FALSE)) {
            if (y_n("Drink from the sink?") == 'y') {
                drinksink();
                return ECMD_TIME;
            }
            ++drink_ok_extra;
        }
        /* Or are you surrounded by water? */
        if (Underwater && !u.uswallow) {
            if (y_n("Drink the water around you?") == 'y') {
                pline("Do you know what lives in this water?");
                return ECMD_TIME;
            }
            ++drink_ok_extra;
        }
        if (has_coating(u.ux, u.uy, COAT_POTION)
            || has_coating(u.ux, u.uy, COAT_BLOOD)) {
            if (y_n("Drink liquid on the floor?") == 'y') {
                pline("Do you know how many bugs there are on the floor?");
                return ECMD_TIME;
            }
            ++drink_ok_extra;
        }
    }

    otmp = getobj("drink", drink_ok, GETOBJ_NOFLAGS);
    if (!otmp)
        return ECMD_CANCEL;

    /*
     * 3.6:  quan > 1 used to be left to useup(), but we need to
     * force the current potion to be unworn, and don't want to do
     * that for the entire stack when starting with more than 1.
     * [Drinking a wielded potion of polymorph can trigger a shape
     * change which causes hero's weapon to be dropped.  In 3.4.x,
     * that led to an "object lost" panic since subsequent useup()
     * was no longer dealing with an inventory item.  Unwearing
     * the current potion is intended to keep it in inventory.]
     *
     * 5.0: switch back to relying on useup() unless the object is
     * actually worn.  Otherwise drinking a stack of unpaid potions
     * one by one in a shop makes each one a separate used-up item
     * for 'Ix' invent display and for itemized shop billing instead
     * of having a single stack with quantity greater than 1.
     */
    if (otmp->owornmask) {
        if (otmp->quan > 1L) {
            otmp = splitobj(otmp, 1L);
            otmp->owornmask = 0L; /* rest of original stack is unaffected */
        } else {
            remove_worn_item(otmp, FALSE);
        }
    }
    otmp->in_use = TRUE; /* you've opened the stopper */

    if (objdescr_is(otmp, "milky")
        && !(svm.mvitals[PM_GHOST].mvflags & G_GONE)
        && !rn2(POTION_OCCUPANT_CHANCE(svm.mvitals[PM_GHOST].born))) {
        ghost_from_bottle();
        debottle_potion(otmp);
        return ECMD_TIME;
    } else if (objdescr_is(otmp, "smoky")
               && !(svm.mvitals[PM_DJINNI].mvflags & G_GONE)
               && !rn2(POTION_OCCUPANT_CHANCE(svm.mvitals[PM_DJINNI].born))) {
        djinni_from_bottle(otmp);
        debottle_potion(otmp);
        return ECMD_TIME;
    }
    return dopotion(otmp);
}

int
dopotion(struct obj *otmp)
{
    int retval;

    otmp->in_use = TRUE;
    gp.potion_nothing = gp.potion_unkn = 0;
    if ((retval = peffects(otmp)) >= 0)
        return retval ? ECMD_TIME : ECMD_OK;

    if (gp.potion_nothing) {
        gp.potion_unkn++;
        You("have a %s feeling for a moment, then it passes.",
            Hallucination ? "normal" : "peculiar");
    }
    if (otmp->dknown && !objects[otmp->otyp].oc_name_known) {
        if (!gp.potion_unkn) {
            makeknown(otmp->otyp);
            more_experienced(0, 10);
        } else
            trycall(otmp);
    }
    useup(otmp);
    return ECMD_TIME;
}

/* potion or spell of restore ability; for spell, otmp is a temporary
   spellbook object that will be blessed if hero is skilled in healing */
staticfn void
peffect_restore_ability(struct obj *otmp)
{
    gp.potion_unkn++;
    if (otmp->cursed) {
        pline("Ulch!  This makes you feel mediocre!");
        return;
    } else {
        int i, ii;

        /* unlike unicorn horn, overrides Fixed_abil;
           does not recover temporary strength loss due to hunger
           or temporary dexterity loss due to wounded legs */
        pline("Wow!  This makes you feel %s!",
              (!otmp->blessed) ? "good"
              : unfixable_trouble_count(FALSE) ? "better"
                : "great");
        i = rn2(A_MAX); /* start at a random point */
        for (ii = 0; ii < A_MAX; ii++) {
            int lim = AMAX(i);

            /* this used to adjust 'lim' for A_STR when u.uhs was
               WEAK or worse, but that's handled via ATEMP(A_STR) now */
            if (ABASE(i) < lim) {
                ABASE(i) = lim;
                /* reset stat abuse (but not exercise) to 0 as well */
                AEXE(i) = max(AEXE(i), 0);

                disp.botl = TRUE;
                /* only first found if not blessed */
                if (!otmp->blessed)
                    break;
            }
            if (++i >= A_MAX)
                i = 0;
        }

        /* when using the potion (not the spell) also restore lost levels,
           to make the potion more worth keeping around for players with
           the spell or with a unihorn; this is better than full healing
           in that it can restore all of them, not just half, and a
           blessed potion restores them all at once */
        if (otmp->otyp == POT_RESTORE_ABILITY && u.ulevel < u.ulevelmax) {
            do {
                pluslvl(FALSE);
            } while (u.ulevel < u.ulevelmax && otmp->blessed);
        }
    }
}

staticfn void
peffect_hallucination(struct obj *otmp)
{
    if (Halluc_resistance) {
        gp.potion_nothing++;
        return;
    } else if (Hallucination) {
        gp.potion_nothing++;
    }
    (void) make_hallucinated(itimeout_incr(HHallucination,
                                           rn1(200, 600 - 300 * bcsign(otmp))),
                             TRUE, 0L);
    if ((otmp->blessed && !rn2(3)) || (!otmp->cursed && !rn2(6))) {
        You("perceive yourself...");
        display_nhwindow(WIN_MESSAGE, FALSE);
        enlightenment(MAGICENLIGHTENMENT, ENL_GAMEINPROGRESS);
        Your("awareness re-normalizes.");
        exercise(A_WIS, TRUE);
    }
}

staticfn void
peffect_blood(struct obj *otmp) {
    if (is_vampire(gy.youmonst.data)
        || (uarmh && has_oprop(uarmh, OPROP_SANGUINE))) {
        You_feel("better.");
        healup(8 + d(4 + 2 * bcsign(otmp), 4), !otmp->cursed ? 1 : 0,
           !!otmp->blessed, !otmp->cursed);
        if (uarmh && has_oprop(uarmh, OPROP_SANGUINE) && !uarmh->pknown) {
            uarmh->pknown = TRUE;
            update_inventory();
        }
    } else {
        pline("Yech! This tastes like blood!");
    }
    if (ismnum(otmp->corpsenm)) {
        cprefx(otmp->corpsenm);
        cpostfx(otmp->corpsenm);
    }
    u.uhunger += (otmp->odiluted ? 5 : 10);
    newuhs(FALSE);
    gp.potion_unkn++;
}

staticfn void
peffect_honey(struct obj *otmp) {
    if (Hallucination) {
        pline("Sweet %s, %s, that's not honey! That's ascii text!",
                align_gname(u.ualign.type), svp.plname);
    } else {
        pline(otmp->cursed ? "Ugh, it's spoiled." : "Delicious!");
        gp.potion_unkn++;
    }
    if (otmp->blessed && !otmp->odiluted)
        incr_itimeout(&HRegeneration, d(3, 3));
    u.uhunger += 20 * (2 + bcsign(otmp));
    newuhs(FALSE);
}

staticfn void
peffect_dye(struct obj *otmp) {
    if (otmp->cursed)
        urgent_pline("You dye...");
    else
        pline("What a colorful taste!");
    if (has_odye(otmp))
        pline("Your lips turn %s.", dye_to_name(otmp));
    exercise(A_CHA, FALSE);
    gp.potion_unkn++;
}

staticfn void
peffect_water(struct obj *otmp)
{
    if (!otmp->blessed && !otmp->cursed) {
        pline("This tastes like %s.", hliquid("water"));
        u.uhunger += rnd(10);
        newuhs(FALSE);
        return;
    }
    gp.potion_unkn++;
    if (mon_hates_blessings(&gy.youmonst) /* undead or demon */
        || u.ualign.type == A_CHAOTIC) {
        if (otmp->blessed) {
            pline("This burns like %s!", hliquid("acid"));
            exercise(A_CON, FALSE);
            if (ismnum(u.ulycn)) {
                Your("affinity to %s disappears!",
                     makeplural(mons[u.ulycn].pmnames[NEUTRAL]));
                if (gy.youmonst.data == &mons[u.ulycn])
                    you_unwere(FALSE);
                set_ulycn(NON_PM); /* cure lycanthropy */
            }
            losehp(Maybe_Adjust_Phys(d(2, 6), STRANGE_OBJECT),
                   "tonic of holy water",
                   KILLED_BY_AN);
        } else if (otmp->cursed) {
            You_feel("quite proud of yourself.");
            healup(d(2, 6), 0, 0, 0);
            if (ismnum(u.ulycn) && !Upolyd)
                you_were();
            exercise(A_CON, TRUE);
        }
    } else {
        if (otmp->blessed) {
            You_feel("full of awe.");
            make_sick(0L, (char *) 0, TRUE, SICK_ALL);
            exercise(A_WIS, TRUE);
            exercise(A_CON, TRUE);
            if (ismnum(u.ulycn))
                you_unwere(TRUE); /* "Purified" */
            /* make_confused(0L, TRUE); */
        } else {
            if (u.ualign.type == A_LAWFUL) {
                pline("This burns like %s!", hliquid("acid"));
                losehp(Maybe_Adjust_Phys(d(2, 6), STRANGE_OBJECT),
                       "tonic of unholy water",
                       KILLED_BY_AN);
            } else
                You_feel("full of dread.");
            if (ismnum(u.ulycn) && !Upolyd)
                you_were();
            exercise(A_CON, FALSE);
        }
    }
}

staticfn void
peffect_booze(struct obj *otmp)
{
    gp.potion_unkn++;
    pline("Ooph!  This tastes like %s%s!",
          otmp->odiluted ? "watered down " : "",
          Hallucination ? "dandelion wine" : "liquid fire");
    if (!otmp->blessed) {
        /* booze hits harder if drinking on an empty stomach */
        make_confused(itimeout_incr(HConfusion, d(2 + u.uhs, 8)), FALSE);
    }
    /* the whiskey makes us feel better */
    if (!otmp->odiluted)
        healup(1, 0, FALSE, FALSE);
    u.uhunger += 10 * (2 + bcsign(otmp));
    newuhs(FALSE);
    exercise(A_WIS, FALSE);
    if (otmp->cursed) {
        You("pass out.");
        if (ublindf && ublindf->otyp == SUNGLASSES)
            pline("Good thing you're wearing dark glasses.");
        gm.multi = -rnd(15);
        gn.nomovemsg = "You awake with a headache.";
    }
}

staticfn void
peffect_enlightenment(struct obj *otmp)
{
    if (otmp->cursed) {
        gp.potion_unkn++;
        You("have an uneasy feeling...");
        exercise(A_WIS, FALSE);
    } else {
        if (otmp->blessed) {
            (void) adjattrib(A_INT, 1, FALSE);
            (void) adjattrib(A_WIS, 1, FALSE);
        }
        do_enlightenment_effect();
    }
}

staticfn void
peffect_invisibility(struct obj *otmp)
{
    boolean is_spell = (otmp->oclass == SPBOOK_CLASS);

    /* spell cannot penetrate mummy wrapping */
    if (is_spell && BInvis && uarmc->otyp == MUMMY_WRAPPING) {
        You_feel("rather itchy under %s.", yname(uarmc));
        return;
    }
    if (Invis || Blind || BInvis) {
        gp.potion_nothing++;
    } else {
        self_invis_message();
    }
    if (otmp->blessed && !rn2(HInvis ? 15 : 30))
        HInvis |= FROMOUTSIDE;
    else
        incr_itimeout(&HInvis, d(6 - 3 * bcsign(otmp), 100) + 100);
    newsym(u.ux, u.uy); /* update position */
    if (otmp->cursed) {
        pline("For some reason, you feel your presence is known.");
        aggravate();

        /* doing this gives temporary invisibility, but removes permanent
           invisibility */
        HInvis &= ~FROMOUTSIDE;
    }
}

staticfn void
peffect_see_invisible(struct obj *otmp)
{
    int msg = Invisible && !Blind;
    int permchance = 10 - (HInvis ? 3 : 0) - (HSee_invisible ? 6 : 0);

    gp.potion_unkn++;
    if (otmp->cursed)
        pline("Yecch!  This tastes %s.",
              Hallucination ? "overripe" : "rotten");
    else
        pline(
              Hallucination
              ? "This tastes like 10%% real %s%s all-natural beverage."
              : "This tastes like %s%s.",
              otmp->odiluted ? "reconstituted " : "", fruitname(TRUE));
    if (otmp->otyp == POT_FRUIT_JUICE) {
        u.uhunger += (otmp->odiluted ? 5 : 10) * (2 + bcsign(otmp));
        newuhs(FALSE);
        return;
    }
    if (!otmp->cursed) {
        /* Tell them they can see again immediately, which
         * will help them identify the potion...
         */
        make_blinded(0L, TRUE);
    }
    if (otmp->blessed && !rn2(permchance))
        HSee_invisible |= FROMOUTSIDE;
    else
        incr_itimeout(&HSee_invisible, rn1(100, 750));
    set_mimic_blocking(); /* do special mimic handling */
    see_monsters();       /* see invisible monsters */
    newsym(u.ux, u.uy);   /* see yourself! */
    if (msg && !Blind) {  /* Blind possible if polymorphed */
        You("can see through yourself, but you are visible!");
        gp.potion_unkn--;
    }
}

staticfn void
peffect_paralysis(struct obj *otmp)
{
    if (Free_action) {
        You("stiffen momentarily.");
    } else {
        if (Levitation || Is_airlevel(&u.uz) || Is_waterlevel(&u.uz))
            You("are motionlessly suspended.");
        else if (u.usteed)
            You("are frozen in place!");
        else
            Your("%s are frozen to the %s!", makeplural(body_part(FOOT)),
                 surface(u.ux, u.uy));
        nomul(-(rn1(10, 25 - 12 * bcsign(otmp))));
        gm.multi_reason = "frozen by a tonic";
        gn.nomovemsg = You_can_move_again;
        exercise(A_DEX, FALSE);
    }
}

staticfn void
peffect_sleeping(struct obj *otmp)
{
    if (how_resistant(SLEEP_RES) >= 200) {
        monstseesu(M_SEEN_SLEEP);
        fall_asleep(-resist_reduce(rn1(10, 25 - 12 * bcsign(otmp)), SLEEP_RES), TRUE);
    } else if ((how_resistant(SLEEP_RES) >= 100) || Free_action) {
        monstseesu(M_SEEN_SLEEP);
        You("yawn.");
    } else {
        You("suddenly fall asleep!");
        monstunseesu(M_SEEN_SLEEP);
        fall_asleep(-resist_reduce(rn1(10, 25 - 12 * bcsign(otmp)), SLEEP_RES), TRUE);
    }
}

staticfn int
peffect_monster_detection(struct obj *otmp)
{
    if (otmp->blessed) {
        int i, x, y;

        if (Detect_monsters)
            gp.potion_nothing++;
        gp.potion_unkn++;
        /* after a while, repeated uses become less effective */
        if ((HDetect_monsters & TIMEOUT) >= 300L)
            i = 1;
        else if (otmp->oclass == SPBOOK_CLASS)
            i = rn1(40, 21);
        else /* potion */
            i = rn2(100) + 100;
        incr_itimeout(&HDetect_monsters, i);
        for (x = 1; x < COLNO; x++) {
            for (y = 0; y < ROWNO; y++) {
                if (levl[x][y].glyph == GLYPH_INVISIBLE) {
                    unmap_object(x, y);
                    newsym(x, y);
                }
                if (MON_AT(x, y))
                    gp.potion_unkn = 0;
            }
        }
        /* if swallowed or underwater, fall through to uncursed case */
        if (!u.uswallow && !Underwater) {
            see_monsters();
            if (gp.potion_unkn)
                You_feel("lonely.");
            return 0;
        }
    }
    if (monster_detect(otmp, 0))
        return 1; /* nothing detected */
    exercise(A_WIS, TRUE);
    return 0;
}

staticfn int
peffect_object_detection(struct obj *otmp)
{
    if (object_detect(otmp, 0))
        return 1; /* nothing detected */
    exercise(A_WIS, TRUE);
    return 0;
}

staticfn void
peffect_sickness(struct obj *otmp)
{
    /* If over 200% poison resistant, potions of sickness heal you instead. */
    if (how_resistant(POISON_RES) >= 200) {
        peffect_full_healing(otmp);
        return;
    }
    pline("Yecch!  This stuff tastes like poison.");
    if (otmp->blessed) {
        pline("(But in fact it was mildly stale %s.)", fruitname(TRUE));
        if (!Role_if(PM_HEALER)) {
            /* NB: blessed otmp->fromsink is not possible */
            losehp(1, "mildly contaminated tonic", KILLED_BY_AN);
        }
    } else {
        if (how_resistant(POISON_RES) >= 100)
            pline("(But in fact it was biologically contaminated %s.)",
                  fruitname(TRUE));
        if (Role_if(PM_HEALER)) {
            pline("Fortunately, you have been immunized.");
        } else {
            char contaminant[BUFSZ];
            int typ = rn2(A_MAX);

            Sprintf(contaminant, "%s%s",
                    (how_resistant(POISON_RES) >= 100) ? "mildly " : "",
                    (otmp->fromsink) ? "contaminated tap water"
                    : "contaminated tonic");
            if (!Fixed_abil) {
                poisontell(typ, FALSE);
                (void) adjattrib(typ, -(resist_reduce(rn1(4, 3), POISON_RES) + 1),
                                     1);
            }
            if (how_resistant(POISON_RES) < 100) {
                if (otmp->fromsink)
                    losehp(resist_reduce(rnd(10) + 5 * !!(otmp->cursed), POISON_RES), contaminant,
                            KILLED_BY);
                else
                    losehp(resist_reduce(rnd(10) + 5 * !!(otmp->cursed), POISON_RES), contaminant,
                            KILLED_BY_AN);
            } else {
                /* rnd loss is so that unblessed poorer than blessed */
                losehp(1 + rn2(2), contaminant,
                       (otmp->fromsink) ? KILLED_BY : KILLED_BY_AN);
            }
            exercise(A_CON, FALSE);
        }
    }
    if (Hallucination) {
        You("are shocked back to your senses!");
        (void) make_hallucinated(0L, FALSE, 0L);
    }
}

staticfn void
peffect_confusion(struct obj *otmp)
{
    if (!Confusion) {
        if (Hallucination) {
            pline("What a trippy feeling!");
            gp.potion_unkn++;
        } else
            pline("Huh, What?  Where am I?");
    } else
        gp.potion_nothing++;
    make_confused(itimeout_incr(HConfusion,
                                rn1(7, 16 - 8 * bcsign(otmp))),
                  FALSE);
}

staticfn void
peffect_gain_ability(struct obj *otmp)
{
    int i, ii;
    if (otmp->cursed) {
        pline("Ulch!  That potion tasted foul!");
        if (Fixed_abil) {
            gp.potion_unkn++; /* not potion_nothing because you got message */
            return;
        }
        /* gain a point in an ability by stealing it from another ability;
         * point will always be given to the lowest score and taken from
         * somewhere else, so it can be used somewhat reliably to increase the
         * worst scores */
        int lowest = A_STR; /* attrib_types with lowest known score */
        int nlowest = 0; /* number of attribs with the same lowest known score;
                            pick randomly if tie; start at 0 because we haven't
                            actually evaluated A_STR yet (note assumption that
                            A_STR is first in attrib_types) */
        int highest = A_STR;
        int nhighest = 0;
        for (i = 0; i < A_MAX; ++i) {
            if (ABASE(i) < ABASE(lowest)) {
                lowest = i;
                nlowest = 1;
            }
            else if (ABASE(i) == ABASE(lowest)) {
                nlowest++;
                if (!rn2(nlowest + 1))
                    lowest = i;
            }
            if (ABASE(i) > ABASE(highest)) {
                highest = i;
                nhighest = 1;
            }
            else if (ABASE(i) == ABASE(highest)) {
                nhighest++;
                if (!rn2(nhighest + 1))
                    highest = i;
            }
        }
        if (ABASE(lowest) == ABASE(highest)) {
            /* possible for this if the hero has the same in every attribute */
            gp.potion_unkn++;
            return;
        }
        adjattrib(highest, -2, 0);
        adjattrib(lowest, 2, 0);
    } else if (Fixed_abil) {
        gp.potion_nothing++;
    } else {
        char response = '*'; /* random by default */
        uchar attr_selected;
        /* Ability scores are defined in a different order than they're
            * displayed on the status line. The menu presents them in display
            * order, so we need to map them to their real order in the case of
            * a blessed potion that presented a menu. */
        int attribs[A_MAX] = {A_STR, A_DEX, A_CON, A_INT, A_WIS, A_CHA};
        if (otmp->blessed) {
            /* Allow the player to choose what to increase, and give a bit
                * more increase than an uncursed potion. */
            menu_item *choice = (menu_item *) 0;
            winid win = create_nhwindow(NHW_MENU);
            anything any;
            char attrname[BUFSZ];
            static const char* attrnames[A_MAX] = {
                "Strength", "Dexterity", "Constitution", "Intelligence",
                "Wisdom", "Charisma"
            };
            start_menu(win, MENU_BEHAVE_STANDARD);
            for (ii = 0; ii < A_MAX; ii++) {
                if (ABASE(attribs[ii]) < ATTRMAX(attribs[ii])) {
                    Strcpy(attrname, attrnames[ii]);
                    any.a_char = 'a' + ii;
                }
                else {
                    Sprintf(attrname, "    %s (MAX)", attrnames[ii]);
                    any.a_char = 0;
                }
                add_menu(win, &nul_glyphinfo, &any, any.a_char, '\0',
                            ATR_NONE, NO_COLOR, attrname, MENU_ITEMFLAGS_NONE);
            }
            any.a_char = '*';
            add_menu(win, &nul_glyphinfo, &any, any.a_char, '*', ATR_NONE,
                        NO_COLOR,
                        "pick one randomly", MENU_ITEMFLAGS_NONE);
            end_menu(win, "What attribute do you want to increase?");
            if (select_menu(win, PICK_ONE, &choice) <= 0) {
                /* cancelled; pick one randomly */
                response = '*';
            }
            else {
                response = choice->item.a_char;
                free((genericptr_t) choice);
            }
            destroy_nhwindow(win);
        }

        if (response == '*') {
            /* Shuffle the attributes. (Fisher-Yates) */
            for (ii = A_MAX-1; ii >= 1; ii--) {
                int tmp = attribs[ii];
                i = rn2(ii + 1);
                attribs[ii] = attribs[i];
                attribs[i] = tmp;
            }
            for (ii = 0; ii < A_MAX; ii++) {
                /* only give "your X is already as high as it can get"
                    message on last attempt */
                if (adjattrib(attribs[ii], otmp->blessed ? rnd(2) : 1,
                                (ii == A_MAX - 1) ? 0 : -1)) {
                    break;
                }
            }
        } else {
            /* non-* response should always mean blessed potion */
            attr_selected = attribs[response - 'a'];
            adjattrib(attr_selected, rnd(2), 0);
        }
    }
}

staticfn void
peffect_speed(struct obj *otmp)
{
    boolean is_speed = (otmp->otyp == POT_SPEED);

    /* skip when mounted; heal_legs() would heal steed's legs */
    if (is_speed && Wounded_legs && !otmp->cursed && !u.usteed) {
        heal_legs(0);
        gp.potion_unkn++;
        return;
    }

    speed_up(rn1(10, 100 + 60 * bcsign(otmp)));

    /* non-cursed potion grants intrinsic speed */
    if (is_speed && !otmp->cursed && !(HFast & INTRINSIC)) {
        Your("quickness feels very natural.");
        HFast |= FROMOUTSIDE;
    }
}

staticfn void
peffect_blindness(struct obj *otmp)
{
    if (Blind || ((HBlinded || EBlinded) && BBlinded))
        gp.potion_nothing++;
    make_blinded(itimeout_incr(BlindedTimeout,
                               rn1(200, 250 - 125 * bcsign(otmp))),
                 (boolean) !Blind);
}

staticfn void
peffect_teleportitis(struct obj *otmp)
{
    if (!otmp->cursed)
        tele();
    incr_itimeout(&HTeleportation, rn1(50, 250));
}

staticfn void
peffect_gain_level(struct obj *otmp)
{
    if (otmp->cursed) {
        boolean on_lvl_1 = (ledger_no(&u.uz) == 1);

        gp.potion_unkn++;
        /* they went up a level */
        if (on_lvl_1 ? u.uhave.amulet : Can_rise_up(u.ux, u.uy, &u.uz)) {
            int newlev;
            d_level newlevel;

            if (on_lvl_1) {
                assign_level(&newlevel, &earth_level);
            } else {
                newlev = depth(&u.uz) - 1;
                get_level(&newlevel, newlev);
                if (on_level(&newlevel, &u.uz)) {
                    pline("It tasted bad.");
                    return;
                }
            }
            You("rise up, through the %s!", ceiling(u.ux, u.uy));
            goto_level(&newlevel, FALSE, FALSE, FALSE);
        } else {
            You("have an uneasy feeling.");
        }
        return;
    }
    pluslvl(FALSE);
    /* blessed potions place you at a random spot in the
       middle of the new level instead of the low point */
    if (otmp->blessed)
        u.uexp = rndexp(TRUE);
}

staticfn void
peffect_healing(struct obj *otmp)
{
    You_feel("better.");
    healup(8 + d(4 + 2 * bcsign(otmp), 4), !otmp->cursed ? 1 : 0,
           !!otmp->blessed, !otmp->cursed);
    exercise(A_CON, TRUE);
}

staticfn void
peffect_extra_healing(struct obj *otmp)
{
    You_feel("much better.");
    healup(16 + d(4 + 2 * bcsign(otmp), 8),
           otmp->blessed ? 5 : !otmp->cursed ? 2 : 0, !otmp->cursed,
           TRUE);
    (void) make_hallucinated(0L, TRUE, 0L);
    exercise(A_CON, TRUE);
    exercise(A_STR, TRUE);
    /* blessed potion also heals wounded legs unless riding (where leg
       wounds apply to the steed rather than to the hero) */
    if (Wounded_legs && (otmp->blessed && !u.usteed))
        heal_legs(0);
}

staticfn void
peffect_full_healing(struct obj *otmp)
{
    You_feel("completely healed.");
    healup(400, 4 + 4 * bcsign(otmp), !otmp->cursed, TRUE);
    /* Restore one lost level if blessed */
    if (otmp->blessed && u.ulevel < u.ulevelmax) {
        /* when multiple levels have been lost, drinking
           multiple potions will only get half of them back */
        u.ulevelmax -= 1;
        pluslvl(FALSE);
    }
    (void) make_hallucinated(0L, TRUE, 0L);
    exercise(A_STR, TRUE);
    exercise(A_CON, TRUE);
    /* blessed potion heals wounded legs even when riding (so heals steed's
       legs--it's magic); uncursed potion heals hero's legs unless riding */
    if (Wounded_legs && (otmp->blessed || (!otmp->cursed && !u.usteed)))
        heal_legs(0);
}

staticfn void
peffect_levitation(struct obj *otmp)
{
    /*
     * BLevitation will be set if levitation is blocked due to being
     * inside rock (currently or formerly in phazing xorn form, perhaps)
     * but it doesn't prevent setting or incrementing Levitation timeout
     * (which will take effect after escaping from the rock if it hasn't
     * expired by then).
     */
    if (!Levitation && !BLevitation) {
        /* kludge to ensure proper operation of float_up() */
        set_itimeout(&HLevitation, 1L);
        float_up();
        /* This used to set timeout back to 0, then increment it below
           for blessed and uncursed effects.  But now we leave it so
           that cursed effect yields "you float down" on next turn.
           Blessed and uncursed get one extra turn duration. */
    } else /* already levitating, or can't levitate */
        gp.potion_nothing++;

    if (otmp->cursed) {
        stairway *stway;

        /* 'already levitating' used to block the cursed effect(s)
           aside from ~I_SPECIAL; it was not clear whether that was
           intentional; either way, it no longer does (as of 3.6.1) */
        HLevitation &= ~I_SPECIAL; /* can't descend upon demand */
        if (BLevitation) {
            ; /* rising via levitation is blocked */
        } else if ((stway = stairway_at(u.ux, u.uy)) != 0 && stway->up) {
            (void) doup();
            /* in case we're already Levitating, which would have
               resulted in incrementing 'nothing' */
            gp.potion_nothing = 0; /* not nothing after all */
        } else if (has_ceiling(&u.uz)) {
            int dmg = rnd(!uarmh ? 10 : !hard_helmet(uarmh) ? 6 : 3);

            You("hit your %s on the %s.", body_part(HEAD),
                ceiling(u.ux, u.uy));
            losehp(Maybe_Adjust_Phys(dmg, STRANGE_OBJECT),
                   "colliding with the ceiling",
                   KILLED_BY);
            gp.potion_nothing = 0; /* not nothing after all */
        }
    } else if (otmp->blessed) {
        /* at this point, timeout is already at least 1 */
        incr_itimeout(&HLevitation, rn1(50, 250));
        /* can descend at will (stop levitating via '>') provided timeout
           is the only factor (ie, not also wearing Lev ring or boots) */
        HLevitation |= I_SPECIAL;
    } else /* timeout is already at least 1 */
        incr_itimeout(&HLevitation, rn1(140, 10));

    if (Levitation && IS_SINK(levl[u.ux][u.uy].typ))
        spoteffects(FALSE);
    /* levitating blocks flying */
    float_vs_flight();
}

staticfn void
peffect_gain_energy(struct obj *otmp)
{
    int num;

    if (otmp->cursed)
        You_feel("lackluster.");
    else
        pline("Magical energies course through your body.");

    /* old: num = rnd(5) + 5 * otmp->blessed + 1;
     *      blessed:  +7..11 max & current (+9 avg)
     *      uncursed: +2.. 6 max & current (+4 avg)
     *      cursed:   -2.. 6 max & current (-4 avg)
     * new: (3.6.0)
     *      blessed:  +3..18 max (+10.5 avg), +9..54 current (+31.5 avg)
     *      uncursed: +2..12 max (+ 7   avg), +6..36 current (+21   avg)
     *      cursed:   -1.. 6 max (- 3.5 avg), -3..18 current (-10.5 avg)
     */
    num = d(otmp->blessed ? 3 : !otmp->cursed ? 2 : 1, 6);
    if (otmp->cursed)
        num = -num; /* subtract instead of add when cursed */
    u.uenmax += num;
    if (u.uenmax > u.uenpeak)
        u.uenpeak = u.uenmax;
    else if (u.uenmax <= 0)
        u.uenmax = 0;
    u.uen += 3 * num;
    if (u.uen > u.uenmax)
        u.uen = u.uenmax;
    else if (u.uen <= 0)
        u.uen = 0;
    disp.botl = TRUE;
    exercise(A_WIS, TRUE);
}

staticfn void
peffect_oil(struct obj *otmp)
{
    boolean good_for_you = FALSE, vulnerable;

    if (otmp->lamplit) {
        if (likes_fire(gy.youmonst.data)) {
            pline("Ahh, a refreshing drink.");
            good_for_you = TRUE;
        } else {
            /*
             * Note: if poly'd into green slime, hero ought to take
             * extra damage, but drinking potions in that form isn't
             * possible so there's no need to try to handle that.
             */
            You("burn your %s.", body_part(FACE));
            /* fire damage */
            vulnerable = !Fire_resistance || Cold_resistance;
            losehp(d(vulnerable ? 4 : 2, 4),
                   "quaffing a burning tonic of oil",
                   KILLED_BY);
        }
        /*
         * This is slightly iffy because the burning isn't being
         * spread across the body.  But the message is "the slime
         * that covers you burns away" and having that follow
         * "you burn your face" seems consistent enough.
         */
        burn_away_slime();
    } else if (otmp->cursed) {
        pline("This tastes like castor oil.");
    } else {
        pline("That was smooth!");
    }
    exercise(A_WIS, good_for_you);
}

staticfn void
peffect_acid(struct obj *otmp)
{
    if (Acid_resistance) {
        /* Not necessarily a creature who _likes_ acid */
        pline("This tastes %s.", Hallucination ? "tangy" : "sour");
    } else {
        int dmg;

        pline("This burns%s!",
              otmp->blessed ? " a little" : otmp->cursed ? " a lot"
                                                         : " like acid");
        dmg = d(otmp->cursed ? 2 : 1, otmp->blessed ? 4 : 8);
        losehp(Maybe_Adjust_Phys(dmg, STRANGE_OBJECT), "tonic of acid",
               KILLED_BY_AN);
        exercise(A_CON, FALSE);
    }
    if (Stoned)
        fix_petrification();
    gp.potion_unkn++; /* holy/unholy water can burn like acid too */
}

staticfn void
peffect_polymorph(struct obj *otmp)
{
    You_feel("a little %s.", Hallucination ? "normal" : "strange");
    if (!Unchanging) {
        if (!otmp->blessed || (u.umonnum != u.umonster))
            polyself(POLY_NOFLAGS);
        else {
            polyself(POLY_CONTROLLED|POLY_LOW_CTRL);
            if (u.mtimedone && u.umonnum != u.umonster)
                u.mtimedone = min(u.mtimedone, rn2(15) + 10);
        }
    }
}

staticfn void
peffect_waste(struct obj *otmp)
{
    if (Poison_resistance && Acid_resistance) {
        pline(Hallucination ? "This gives you superpowers!" : "That tasted vile!");
    } else {
        int dmg;
        dmg = d(otmp->cursed ? 1 : 2, otmp->blessed ? 8 : 4);
        pline("You're drinking toxic waste!");
        losehp(Maybe_Adjust_Phys(dmg, STRANGE_OBJECT),
                "tonic of volatile chemicals", KILLED_BY_AN);
        exercise(A_CHA, FALSE);
    }
}

staticfn void
peffect_alkahest(struct obj *otmp)
{
    if (Acid_resistance) {
        /* Not necessarily a creature who _likes_ acid */
        pline("This tastes utterly flavorless.");
    } else {
        int dmg;
        pline("Your insides are dissolving!");
        dmg = d(otmp->cursed ? 8 : 10, otmp->blessed ? 8 : 4);
        losehp(dmg, "drinking universal solvent", KILLED_BY);
        exercise(A_CON, FALSE);
    }
    if (Stoned)
        fix_petrification();
    gp.potion_unkn++; /* holy/unholy water can burn like acid too */
}

int
peffects(struct obj *otmp)
{
    switch (otmp->otyp) {
    case POT_RESTORE_ABILITY:
    case SPE_RESTORE_ABILITY:
        peffect_restore_ability(otmp);
        break;
    case POT_HALLUCINATION:
        peffect_hallucination(otmp);
        break;
    case POT_BLOOD:
        peffect_blood(otmp);
        break;
    case POT_HONEY:
        peffect_honey(otmp);
        break;
    case POT_DYE:
        peffect_dye(otmp);
        break;
    case POT_WATER:
        peffect_water(otmp);
        break;
    case POT_BOOZE:
        peffect_booze(otmp);
        break;
    case POT_ENLIGHTENMENT:
        peffect_enlightenment(otmp);
        break;
    case SPE_INVISIBILITY:
    case POT_INVISIBILITY:
        peffect_invisibility(otmp);
        break;
    case POT_SEE_INVISIBLE: /* tastes like fruit juice in Rogue */
    case POT_FRUIT_JUICE:
        peffect_see_invisible(otmp);
        break;
    case POT_PARALYSIS:
        peffect_paralysis(otmp);
        break;
    case POT_SLEEPING:
        peffect_sleeping(otmp);
        break;
    case POT_MONSTER_DETECTION:
    case SPE_DETECT_MONSTERS:
        if (peffect_monster_detection(otmp))
            return 1;
        break;
    case POT_OBJECT_DETECTION:
    case SPE_DETECT_TREASURE:
        if (peffect_object_detection(otmp))
            return 1;
        break;
    case POT_SICKNESS:
        peffect_sickness(otmp);
        break;
    case POT_CONFUSION:
        peffect_confusion(otmp);
        break;
    case POT_GAIN_ABILITY:
        peffect_gain_ability(otmp);
        break;
    case POT_SPEED:
    case SPE_HASTE_SELF:
        peffect_speed(otmp);
        break;
    case POT_BLINDNESS:
        peffect_blindness(otmp);
        break;
    case POT_TELEPORTITIS:
        peffect_teleportitis(otmp);
        break;
    case POT_GAIN_LEVEL:
        peffect_gain_level(otmp);
        break;
    case POT_HEALING:
        peffect_healing(otmp);
        break;
    case POT_EXTRA_HEALING:
        peffect_extra_healing(otmp);
        break;
    case POT_FULL_HEALING:
        peffect_full_healing(otmp);
        break;
    case POT_LEVITATION:
    case SPE_LEVITATION:
        peffect_levitation(otmp);
        break;
    case POT_GAIN_ENERGY: /* M. Stephenson */
        peffect_gain_energy(otmp);
        break;
    case POT_OIL: /* P. Winner */
        peffect_oil(otmp);
        break;
    case POT_ACID:
        peffect_acid(otmp);
        break;
    case POT_POLYMORPH:
        peffect_polymorph(otmp);
        break;
    case POT_HAZARDOUS_WASTE:
        peffect_waste(otmp);
        break;
    case POT_ALKAHEST:
        peffect_alkahest(otmp);
        break;
    default:
        impossible("What a comic tonic! (%u)", otmp->otyp);
        return 0;
    }
    return -1;
}

void
healup(int nhp, int nxtra, boolean curesick, boolean cureblind)
{
    if (nhp) {
        if (Upolyd) {
            u.mh += nhp;
            if (u.mh > u.mhmax)
                u.mh = (u.mhmax += nxtra);
        } else {
            u.uhp += nhp;
            if (u.uhp > u.uhpmax) {
                u.uhp = (u.uhpmax += nxtra);
                if (u.uhpmax > u.uhppeak)
                    u.uhppeak = u.uhpmax;
            }
        }
    }
    if (cureblind) {
        /* 3.6.1: it's debatable whether healing magic should clean off
           mundane 'dirt', but if it doesn't, blindness isn't cured */
        u.ucreamed = 0;
        make_blinded(0L, TRUE);
        /* heal deafness too */
        make_deaf(0L, TRUE);
    }
    if (curesick) {
        make_vomiting(0L, TRUE);
        make_sick(0L, (char *) 0, TRUE, SICK_ALL);
    }
    disp.botl = TRUE;
    return;
}

void
strange_feeling(struct obj *obj, const char *txt)
{
    if (flags.beginner || !txt)
        You("have a %s feeling for a moment, then it passes.",
            Hallucination ? "normal" : "strange");
    else
        pline1(txt);

    if (!obj) /* e.g., crystal ball finds no traps */
        return;

    if (obj->dknown)
        trycall(obj);

    useup(obj);
}

static const char *bottlenames[] = { "bottle", "phial", "flagon", "carafe",
                              "flask",  "jar",   "vial" };
static const char *hbottlenames[] = {
    "jug", "pitcher", "barrel", "tin", "bag", "box", "glass", "beaker",
    "tumbler", "vase", "flowerpot", "pan", "thingy", "mug", "teacup",
    "teapot", "keg", "bucket", "thermos", "amphora", "wineskin", "parcel",
    "bowl", "ampoule"
};

const char *
bottlename(void)
{
    if (Hallucination)
        return ROLL_FROM(hbottlenames);
    else
        return ROLL_FROM(bottlenames);
}

/* handle item dipped into water potion or steed saddle splashed by same */
staticfn boolean
H2Opotion_dip(
    struct obj *potion,    /* water */
    struct obj *targobj,   /* item being dipped into the water */
    boolean useeit,        /* will hero see the glow/aura? */
    const char *objphrase) /* "Your widget glows" or "Steed's saddle glows" */
{
    void (*func)(struct obj *) = (void (*)(struct obj *)) 0;
    const char *glowcolor = 0;
#define COST_alter (-2)
#define COST_none (-1)
    int costchange = COST_none;
    boolean altfmt = FALSE, res = FALSE;

    if (!potion || potion->otyp != POT_WATER)
        return FALSE;

    if (potion->blessed) {
        if (targobj->cursed) {
            func = uncurse;
            glowcolor = NH_AMBER;
            costchange = COST_UNCURS;
        } else if (!targobj->blessed) {
            func = bless;
            glowcolor = NH_LIGHT_BLUE;
            costchange = COST_alter;
            altfmt = TRUE; /* "with a <color> aura" */
            u.uconduct.holy_water++;
        }
    } else if (potion->cursed) {
        if (targobj->blessed) {
            func = unbless;
            glowcolor = "brown";
            costchange = COST_UNBLSS;
        } else if (!targobj->cursed) {
            func = curse;
            glowcolor = NH_BLACK;
            costchange = COST_alter;
            altfmt = TRUE;
        }
    } else {
        /* dipping into uncursed water; carried() check skips steed saddle */
        if (carried(targobj)) {
            gm.mentioned_water = FALSE; /* water_damage() might set this */
            if (water_damage(targobj, 0, TRUE) != ER_NOTHING)
                res = TRUE;
            if (gm.mentioned_water)
                makeknown(POT_WATER);
            gm.mentioned_water = FALSE;
        }
    }
    if (func) {
        /* give feedback before altering the target object;
           this used to set obj->bknown even when not seeing
           the effect; now hero has to see the glow, and bknown
           is cleared instead of set if perception is distorted */
        if (useeit) {
            glowcolor = hcolor(glowcolor);
            if (altfmt)
                pline("%s with %s aura.", objphrase, an(glowcolor));
            else
                pline("%s %s.", objphrase, glowcolor);
            iflags.last_msg = PLNMSG_OBJ_GLOWS;
            targobj->bknown = !Hallucination;
        } else {
            /* didn't see what happened:  forget the BUC state if that was
               known unless the bless/curse state of the water is known;
               without this, hero would know the new state even without
               seeing the glow; priest[ess] will immediately relearn it */
            if (!potion->bknown || !potion->dknown)
                targobj->bknown = 0;
            /* [should the bknown+dknown exception require that water
               be discovered or at least named?] */
        }
        /* potions of water are the only shop goods whose price depends
           on their curse/bless state */
        if (targobj->unpaid && targobj->otyp == POT_WATER) {
            if (costchange == COST_alter)
                /* added blessing or cursing; update shop
                   bill to reflect item's new higher price */
                alter_cost(targobj, 0L);
            else if (costchange != COST_none)
                /* removed blessing or cursing; you
                   degraded it, now you'll have to buy it... */
                costly_alteration(targobj, costchange);
        }
        /* finally, change curse/bless state */
        (*func)(targobj);
        res = TRUE;
    }
    return res;
#undef COST_alter
#undef COST_none
}

/* used when blessed or cursed scroll of light interacts with artifact light;
   if the lit object (Sunsword or gold dragon scales/mail) doesn't resist,
   treat like dipping it in holy or unholy water (BUC change, glow message) */
void
impact_arti_light(
    struct obj *obj, /* wielded Sunsword or worn gold dragon scales/mail */
    boolean worsen,  /* True: lower BUC state unless already cursed;
                      * False: raise BUC state unless already blessed */
    boolean seeit)   /* True: give "<obj> glows <color>" message */
{
    struct obj *otmp;

    /* if already worst/best BUC it can be, or if it resists, do nothing */
    if ((worsen ? obj->cursed : obj->blessed) || obj_resists(obj, 25, 75))
        return;

    /* curse() and bless() take care of maybe_adjust_light() */
    otmp = mksobj(POT_WATER, TRUE, FALSE);
    if (worsen)
        curse(otmp);
    else
        bless(otmp);
    H2Opotion_dip(otmp, obj, seeit, seeit ? Yobjnam2(obj, "glow") : "");
    dealloc_obj(otmp);
#if 0   /* defer this until caller has used up the scroll so it won't be
         * visible; player was told that it disappeared as hero read it */
    if (carried(obj)) /* carried() will always be True here */
        update_inventory();
#endif
    return;
}

/* check if a section of floor has already been coated */
boolean
has_coating(coordxy x, coordxy y, short coatflags) {
    return (IS_COATABLE(levl[x][y].typ)
            && (levl[x][y].coat_info & coatflags) != 0);
}

/* add a coating to the floor */
boolean
add_coating(coordxy x, coordxy y, short coatflags, int pindex) {
    if (!coatflags || !IS_COATABLE(levl[x][y].typ))
        return FALSE;

    /* If in mklev we need to clear the coat info first. */
    if (gi.in_mklev)
        levl[x][y].coat_info = 0;
    /* Mud is special*/
    if ((coatflags & COAT_POTION) && pindex == POT_WATER
        && levl[x][y].submask == SM_DIRT) {
        coatflags &= ~COAT_POTION;
        coatflags |= COAT_MUD;
        pindex = 0;
    }
    levl[x][y].coat_info |= coatflags;
    if ((coatflags & COAT_FROST) != 0) {
        remove_coating(x, y, COAT_POTION | COAT_BLOOD | COAT_GRASS);
    }
    if ((coatflags & COAT_MUD) != 0) {
        remove_coating(x, y, COAT_FUNGUS | COAT_GRASS);
    }
    if ((coatflags & COAT_POTION) != 0) {
        remove_coating(x, y, COAT_BLOOD | COAT_FROST | COAT_FUNGUS);
        levl[x][y].pindex = pindex;
        if (pindex == POT_ACID || pindex == POT_ALKAHEST) {
            remove_coating(x, y, COAT_GRASS | COAT_ASHES);
        } else if (pindex < POT_GAIN_ABILITY || pindex > POT_WATER) {
            impossible("coating at <%d,%d> with invalid tonic %d?", x, y, pindex);
        }
        /* Alkahest will burn through floor */
        if (pindex == POT_ALKAHEST && !rn2(4)) {
            struct trap *t = t_at(u.ux, u.uy);
            do_pit(x, y, t ? is_pit(t->ttyp) : FALSE);
        }
    } else if ((coatflags & COAT_BLOOD) != 0) {
        remove_coating(x, y, COAT_POTION | COAT_FROST | COAT_FUNGUS);
        levl[x][y].pindex = pindex;
        if (!ismnum(pindex))
            impossible("coating at <%d,%d> with invalid blood %d?", x, y, pindex);
    } else if ((coatflags & COAT_FUNGUS) != 0) {
        remove_coating(x, y, COAT_BLOOD | COAT_POTION);
        levl[x][y].pindex = pindex;
        if (!ismnum(pindex))
            impossible("coating at <%d,%d> with invalid fungi %d?", x, y, pindex);
        if (mons[pindex].mlet != S_FUNGUS)
            impossible("fungal coating at <%d, %d> with non-fungal monster %d?", x, y, pindex);
        if (pindex == PM_NIGHTCRUST)
            levl[x][y].lit = 1;
    } else if (pindex) {
        /* Removed for blood reasons */
        //impossible("abnormal coating-pindex combo at <%d,%d>?", x, y);
    }
    /* Don't expose squares during mapgen*/
    if (!gi.in_mklev)
        newsym(x, y);
    return TRUE;
}

/* remove a coating from the floor */
boolean
remove_coating(coordxy x, coordxy y, short coatflags) {
    if (!IS_COATABLE(levl[x][y].typ))
        return FALSE;
    if ((coatflags & COAT_FUNGUS) != 0
        && levl[x][y].pindex == PM_NIGHTCRUST) {
        levl[x][y].lit = 0;
        newsym(x, y);
    }
    levl[x][y].coat_info &= ~coatflags;
    if ((coatflags & COAT_MUD) != 0)
        maybe_unhide_at(x, y);
    if (!gi.in_mklev)
        newsym(x, y);
    return TRUE;
}

/* monster slips on a puddle of oil */
boolean
coateffects(coordxy x, coordxy y, struct monst *mon) {
    boolean isyou = (mon == &gy.youmonst);
    boolean banana_peel = svl.level.objects[x][y] && svl.level.objects[x][y]->otyp == BANANA_PEEL;
    char buf[BUFSZ];
    boolean stepper = !((is_flyer(mon->data) || is_floater(mon->data)
                            || amorphous(mon->data) || noncorporeal(mon->data)
                            || mon->data == &mons[PM_IRON_GOLEM])
                        || (isyou && (Levitation || Flying)));
    /* Now the actual coat effects */
    if (stepper && has_coating(x, y, COAT_SHARDS)) {
        if (isyou) {
            if (uarmf) {
                pline("Shards of glass crunch under your %s.",
                    boots_simple_name(uarmf));
            } else if (thick_skinned(mon->data)) {
                pline("Shards of glass crunch under your %s.", makeplural(body_part(FOOT)));
            } else {
                Your("%s are cut by shards of glass!", makeplural(body_part(FOOT)));
                losehp(1, "stepping on broken glass", KILLED_BY);
                shed_blood(gy.youmonst.data, x, y, FALSE);
                make_bleeding(rn1(2, 3), TRUE);
                disp.botl = TRUE;
            }
        } else {
            if (!which_armor(mon, W_ARMF) && !thick_skinned(mon->data)) {
                if (canseemon(mon))
                    pline_mon(mon, "%s steps on some broken glass.", Monnam(mon));
                if (mon->mtame)
                    yelp(mon);
                else
                    growl(mon);
                if (mon->mhp > 1) mon->mhp--;
                shed_blood(mon->data, x, y, FALSE);
                make_mbleeding(mon);
            } else if (!Deaf) {
                You_hear("a soft tinkling.");
            }
        }
        remove_coating(x, y, COAT_SHARDS);
    }
    if (stepper && has_coating(x, y, COAT_MUD)) {
        if (isyou && !(uarmf && objdescr_is(uarmf, "mud boots"))) {
            You("slog through the mud.");
            u.umovement -= 3;
        } else if (mon) {
            mon->movement -= 3;
        } 
    }
    /* From this point onward, coating effects are mutually exclusive. */
    if (stepper && 
        ((has_coating(x, y, COAT_POTION)
            && levl[x][y].pindex == POT_OIL) || banana_peel)) {
        if (banana_peel) {
            if (Blind) Sprintf(buf, "an object");
            else Sprintf(buf, "%s", an(xname(svl.level.objects[x][y])));
        } else {
            potion_coating_text(buf, POT_OIL);
        }
        if (isyou) {
            You("slip on %s%s!", banana_peel ? "" : "a patch of ", buf);
            hurtle(u.dx, u.dy, 1, FALSE);
            gm.multi_reason = "slipping on something";
            gn.nomovemsg = "You regain your footing.";
            if (!banana_peel) makeknown(POT_OIL);
            if (banana_peel)
                record_achievement(ACH_BPEEL);
            make_prone(TRUE);
        } else {
            if (canseemon(mon)) {
                if (!banana_peel) makeknown(POT_OIL);
                pline_mon(mon, "%s slips on %s%s!",
                            Monnam(mon), banana_peel ? "" : "a patch of ", buf);
            }
            mhurtle(mon, mon->mx - x, mon->my - y, 1);
            make_mon_prone(mon, TRUE);
        }
    } else if (stepper && isyou && has_coating(x, y, COAT_POTION)
        && levl[x][y].pindex == POT_HONEY) {
        if ((!Levitation && !Flying) && !rn2(3)) {
            potion_coating_text(buf, POT_HONEY);
            if (uarmf) {
                struct obj *otmp;
                pline("%s in some %s and are yanked from your %s!",
                        Yobjnam2(uarmf, "stick"), buf,
                        makeplural(body_part(FOOT)));
                otmp = uarmf;
                remove_worn_item(otmp, TRUE);
                dropx(otmp);
                record_achievement(ACH_LOST_BOOT);
            } else {
                pline("Some %s sticks to your %s.", buf, body_part(FOOT));
            }
            makeknown(POT_HONEY);
        }
    } else if (stepper && has_coating(x, y, COAT_BLOOD)
                && touch_petrifies(&mons[levl[x][y].pindex])) {
        if (isyou && !uarmf && !Stone_resistance) {
            You("touch %s blood with your %s.",
                pmname(&mons[levl[x][y].pindex], MALE), body_part(FOOT));
            Sprintf(buf, "stepping in %s blood", pmname(&mons[levl[x][y].pindex], MALE));
            instapetrify(buf);
        } else if (!which_armor(mon, W_ARMF) && !resists_ston(mon)) {
            minstapetrify(mon, FALSE);
        }
        remove_coating(x, y, COAT_BLOOD);
    } else if (has_coating(x, y, COAT_FUNGUS)
                && !(isyou && (Levitation || Flying))
                && !(!isyou && !grounded(mon->data))) {
        return moldeffects(x, y, mon);
    }
    return DEADMONSTER(mon);
}

boolean
moldeffects(coordxy x, coordxy y, struct monst *mon)
{
    boolean isyou = (mon == &gy.youmonst);
    boolean flier = (!grounded(mon->data) || (isyou && (Levitation || Flying)));
    struct monst fakemon = cg.zeromonst;
    int pindex = levl[x][y].pindex;

    fakemon.mx = u.ux;
    fakemon.my = u.uy;
    fakemon.cham = pindex;
    set_mon_data(&fakemon, &mons[pindex]);
    if (isyou) {
        passive(&fakemon, flier ? NULL : uarmf,
            TRUE, TRUE, AT_KICK, FALSE);
        if (pindex != PM_NIGHTCRUST
            && pindex != PM_LICHEN)
            end_running(TRUE);
    } else {
        passivemm(mon, &fakemon, TRUE, FALSE,
                    flier ? NULL : which_armor(mon, W_ARMF));
    }
    return DEADMONSTER(mon);
}

/* evaporate potion puddles due to heat */
void
evaporate_potion_puddles(coordxy x, coordxy y) {
    struct obj fakeobj = cg.zeroobj;
    if (!IS_COATABLE(levl[x][y].typ))
        return;
    if (levl[x][y].coat_info & COAT_POTION) {
        fakeobj.otyp = levl[x][y].pindex;
        create_gas_cloud(x, y, 1,
                            levl[x][y].pindex == POT_WATER ? 0 : &fakeobj,
                            levl[x][y].pindex == POT_WATER ? 0 : 3);
        remove_coating(x, y, COAT_POTION);
    }
    if ((levl[x][y].coat_info & COAT_BLOOD) && !rn2(4)) {
        create_gas_cloud(x, y, 1, 0, 0);
        remove_coating(x, y, COAT_BLOOD);
    }
}

/* Liquid spills onto the floor, creating a new coating
   that depends on what is already there. Calls floor_alchemy()
   in order to accomplish this. */
void
floor_spillage(int x, int y, short otyp, int corpsenm) {
    struct obj *objchain, *oldchain;
    if (objects[otyp].oc_class != POTION_CLASS)
        impossible("Trying to spill non-tonic %d on floor?", otyp);
    if (otyp == POT_WATER || otyp == POT_ACID || otyp == POT_ALKAHEST) {
        if ((objchain = svl.level.objects[x][y]) != 0) {
            if (otyp == POT_WATER
                || otyp == POT_ACID
                || otyp == POT_ALKAHEST) {
                while (objchain) {
                    oldchain = objchain;
                    objchain = objchain->nexthere;
                    switch(otyp) {
                    case POT_WATER:
                        water_damage(oldchain, (char *) 0, FALSE);
                        break;
                    case POT_ACID:
                        acid_damage(oldchain);
                        break;
                    case POT_ALKAHEST:
                        if (!is_ascension_obj(oldchain))
                            delobj(oldchain);
                        break;
                    default:
                        impossible("Bad tonic erosion %d? What?", otyp);
                        break;
                    }
                }
            }
        }
    }
    if (has_coating(x, y, COAT_POTION)) {
        if (otyp == levl[x][y].pindex)
            return;
        if (otyp == POT_WATER || levl[x][y].pindex == POT_WATER) {
            if (rn2(2)) add_coating(x, y, COAT_POTION, otyp);
            return;
        }
        floor_alchemy(x, y, otyp);
    } else if (otyp == POT_BLOOD) {
        add_coating(x, y, COAT_BLOOD, corpsenm);
    } else {
        add_coating(x, y, COAT_POTION, otyp);
    }
}

/* mix an otyp with the liquid on the floor. must not be called 
   on bottled potions. */
int
floor_alchemy(int x, int y, short otyp) {
    struct obj fakeobj1, fakeobj2 = cg.zeroobj;
    struct obj *otmp;
    fakeobj1.otyp = otyp;
    fakeobj1.oclass = objects[otyp].oc_class;
    boolean pot = (objects[otyp].oc_class == POTION_CLASS);
    boolean bomb = FALSE;

    /* nothing to do, bail out */
    if (!has_coating(x, y, COAT_POTION))
        return otyp;
    /* Make the mix */
    if (otyp == POT_HAZARDOUS_WASTE
            || levl[x][y].pindex == POT_HAZARDOUS_WASTE)
        bomb = TRUE;
    fakeobj2.otyp = levl[x][y].pindex;
    otyp = mixtype(&fakeobj1, &fakeobj2);
    /* Handle odd mixes */
    if (fakeobj1.oclass == GEM_CLASS) {
        if (!otyp || otyp == STRANGE_OBJECT) {
            return otyp;
        } else if (otyp == POT_WATER) {
            bomb = TRUE;
        }
    } else if (otyp == STRANGE_OBJECT) {
        otmp = mkobj(POTION_CLASS, FALSE);
        otyp = otmp->otyp;
        obfree(otmp, (struct obj *) 0);
    }
    /* Get the results */
    if ((fakeobj1.otyp != otyp) && cansee(x, y)) {
        /* todo: location pline for accessability? */
        if (pot)
            Norep("The liquids on the ground begin to mix.");
        else {
            pline("The liquid on the ground changes color.");
        }
    }
    if (bomb || !rn2(10)) {
        remove_coating(x, y, COAT_POTION);
        explode(x, y, PHYS_EXPL_TYPE, d(1, 10), 0, EXPL_NOXIOUS);
        if (!gi.in_mklev && !svc.context.mon_moving)
            record_achievement(ACH_JUN_ALC);
        return 0;
    } else {
        /* potion coatings are handled by floor_spillage() */
        add_coating(x, y, COAT_POTION, otyp);
    }
    return otyp;
}

/* potion splashes across floor, potentially mixing with extant potions */
void
potion_splatter(coordxy x, coordxy y, int otyp, int corpsenm) {
    int startx = max(x - 1, 0);
    int starty = max(y - 1, 0);
    int stopx = min(x + 1, COLNO - 1);
    int stopy = min(y + 1, ROWNO - 1);

    for (int i = startx; i <= stopx; i++) {
        for (int j = starty; j <= stopy; j++) {
            floor_spillage(i, j, otyp, corpsenm);
        }
    }
}

/* Create some potion clouds */
void
potion_fumigate(coordxy x, coordxy y, struct obj *otmp) {
    int otyp = otmp->otyp;
    /* Some potions do not produce clouds. */
    if (otyp == POT_WATER || otyp == POT_BLOOD
        || otyp == POT_OIL || otyp == POT_HONEY)
        return;
    /* Produce a cloud of potion */
    create_gas_cloud(x, y, 4, otmp, 8);
}

/* The actual effects of hitting a monster with a potion. Pulled out from the guts of 
   potionhit. Return true if it killed the monster */
boolean
potionhit_effects(struct monst *mon, struct obj *obj, boolean your_fault) {
    boolean angermon = your_fault, cureblind = FALSE;
    struct permonst *blood_data;

    switch (obj->otyp) {
    case POT_FULL_HEALING:
        cureblind = TRUE;
        FALLTHROUGH;
        /*FALLTHRU*/
    case POT_EXTRA_HEALING:
        if (!obj->cursed)
            cureblind = TRUE;
        FALLTHROUGH;
        /*FALLTHRU*/
    case POT_HEALING:
        if (obj->blessed)
            cureblind = TRUE;
        if (mon->data == &mons[PM_PESTILENCE])
            goto do_illness;
        FALLTHROUGH;
        /*FALLTHRU*/
    case POT_RESTORE_ABILITY:
    case POT_GAIN_ABILITY:
do_healing:
        angermon = FALSE;
        if (mon->mhp < mon->mhpmax) {
            healmon(mon, mon->mhpmax, 0);
            if (canseemon(mon))
                pline("%s looks sound and hale again.", Monnam(mon));
        }
        if (cureblind)
            mcureblindness(mon, canseemon(mon));
        break;
    case POT_SICKNESS:
        if (mon->data == &mons[PM_PESTILENCE])
            goto do_healing;
        if (dmgtype(mon->data, AD_DISE)
            /* won't happen, see prior goto */
            || dmgtype(mon->data, AD_PEST)
            /* most common case */
            || resists_poison(mon)) {
            if (canseemon(mon))
                pline("%s looks unharmed.", Monnam(mon));
            break;
        }
do_illness:
        if (mon->mhp > 2) {
            mon->mhp /= 2;
            if (canseemon(mon))
                pline("%s looks rather ill.", Monnam(mon));
        }
        break;
    case POT_CONFUSION:
    case POT_BOOZE:
        if (!resist(mon, POTION_CLASS, 0, NOTELL))
            mon->mconf = TRUE;
        break;
    case POT_DYE:
        if (has_odye(obj)) {
            for (struct obj *otmp = mon->minvent; otmp; otmp = otmp->nobj) {
                if (ODYE(obj))
                    dye_obj(otmp, ODYE(obj), your_fault);
            }
            if (canseemon(mon)) {
                pline("%s turns %s!", Monnam(mon), dye_to_name(obj));
                newsym(mon->mx, mon->my);
            }
            mon->minvis = mon->perminvis = 0;
        }
        break;
    case POT_INVISIBILITY: {
        boolean sawit = canspotmon(mon),
                cursed_potion = obj->cursed ? TRUE : FALSE;

        angermon = mon->minvis && cursed_potion;
        mon_set_minvis(mon, cursed_potion);
        if (sawit && !canspotmon(mon)) {
            if (cansee(mon->mx, mon->my))
                map_invisible(mon->mx, mon->my);
        } else if (sawit && cursed_potion) {
            pline("%s briefly seems to be transparent.", Monnam(mon));
            /* see use_misc(muse.c) for comment about map_invisible() */
        } else if (!sawit && canspotmon(mon)) {
            /* if an invisible mon glyph was present, mon_set_minvis()'s
                newsym() has gotten rid of it */
            pline("%s appears!", Monnam(mon));
        }
        break;
    }
    case POT_SLEEPING:
        /* wakeup() doesn't rouse victims of temporary sleep */
        if (sleep_monst(mon, rnd(12), POTION_CLASS)) {
            if (canseemon(mon))
                pline("%s falls asleep.", Monnam(mon));
            slept_monst(mon);
        }
        break;
    case POT_PARALYSIS:
        if (mon->mcanmove) {
            /* really should be rnd(5) for consistency with players
                * breathing potions, but...
                */
            paralyze_monst(mon, rnd(25));
        }
        break;
    case POT_SPEED:
        angermon = FALSE;
        mon_adjust_speed(mon, 1, obj);
        break;
    case POT_BLINDNESS:
        if (haseyes(mon->data) && !mon_perma_blind(mon)) {
            int btmp = 64 + rn2(32)
                        + rn2(32) * !resist(mon, POTION_CLASS, 0, NOTELL);

            btmp += mon->mblinded;
            mon->mblinded = min(btmp, 127);
            mon->mcansee = 0;
        }
        break;
    case POT_TELEPORTITIS:
        u_teleport_mon(mon, TRUE);
        break;
    case POT_WATER:
        if (mon_hates_blessings(mon) /* undead or demon */
            || is_were(mon->data) || is_vampshifter(mon)) {
            if (obj->blessed) {
                pline("%s %s in pain!", Monnam(mon),
                        is_silent(mon->data) ? "writhes" : "shrieks");
                if (!is_silent(mon->data))
                    wake_nearto(mon->mx, mon->my, mon->data->mlevel * 10);
                mon->mhp -= d(2, 6);
                /* should only be by you */
                if (DEADMONSTER(mon))
                    killed(mon);
                else if (is_were(mon->data) && !is_human(mon->data))
                    new_were(mon); /* revert to human */
            } else if (obj->cursed) {
                angermon = FALSE;
                if (canseemon(mon))
                    pline("%s looks healthier.", Monnam(mon));
                healmon(mon, d(8, 6), 0);
                if (is_were(mon->data) && is_human(mon->data)
                    && !Protection_from_shape_changers)
                    new_were(mon); /* transform into beast */
            }
        } else if (mon->data == &mons[PM_GREMLIN]) {
            angermon = FALSE;
            (void) split_mon(mon, (struct monst *) 0);
        } else if (mon->data == &mons[PM_IRON_GOLEM]) {
            if (canseemon(mon))
                pline("%s rusts.", Monnam(mon));
            mon->mhp -= d(1, 6);
            /* should only be by you */
            if (DEADMONSTER(mon))
                killed(mon);
        }
        break;
    case POT_OIL:
        if (obj->lamplit)
            explode_oil(obj, mon->mx, mon->my);
        break;
    case POT_ALKAHEST:
    case POT_ACID:
        if (!resists_acid(mon) && !resist(mon, POTION_CLASS, 0, NOTELL)) {
            int damage;
            if (obj->otyp == POT_ACID) damage = d(obj->cursed ? 2 : 1, obj->blessed ? 4 : 8);
            else damage = d(obj->cursed ? 4 : 6, obj->blessed ? 8 : 4);
            pline("%s %s in pain!", Monnam(mon),
                    is_silent(mon->data) ? "writhes" : "shrieks");
            if (!is_silent(mon->data))
                wake_nearto(mon->mx, mon->my, mon->data->mlevel * 10);
            mon->mhp -= damage;
            if (DEADMONSTER(mon)) {
                if (your_fault)
                    killed(mon);
                else
                    monkilled(mon, "", AD_ACID);
            }
        }
        break;
    case POT_POLYMORPH:
        (void) bhitm(mon, obj);
        break;
    case POT_BLOOD:
        blood_data = &mons[obj->corpsenm < LOW_PM ? PM_HUMAN : obj->corpsenm];
        if (touch_petrifies(blood_data) && !resists_ston(mon))
            minstapetrify(mon, your_fault);
        break;
    /*
    case POT_GAIN_LEVEL:
    case POT_LEVITATION:
    case POT_FRUIT_JUICE:
    case POT_MONSTER_DETECTION:
    case POT_OBJECT_DETECTION:
    case POT_HAZARDOUS_WASTE:
        break;
    */
    }
    /* target might have been killed */
    if (!DEADMONSTER(mon)) {
        if (angermon)
            wakeup(mon, TRUE);
        else
            mon->msleeping = 0;
    }
    return (DEADMONSTER(mon));
}

/* potion obj hits monster mon, which might be youmonst; obj always used up */
void
potionhit(struct monst *mon, struct obj *obj, int how)
{
    const char *botlnam = bottlename();
    boolean isyou = (mon == &gy.youmonst);
    int tx, ty;
    struct obj *saddle = (struct obj *) 0;
    struct permonst *blood_data;
    boolean nocall = FALSE;
    boolean hit_saddle = FALSE, your_fault = (how <= POTHIT_HERO_THROW);

    if (isyou) {
        tx = u.ux, ty = u.uy;
        /* distance = 0; */
        pline_The("%s crashes on your %s and breaks into shards.", botlnam,
                  body_part(HEAD));
        losehp(Maybe_Adjust_Phys(rnd(2), STRANGE_OBJECT),
               (how == POTHIT_OTHER_THROW) ? "propelled tonic" /* scatter */
                                           : "thrown tonic",
               KILLED_BY_AN);
        /* Disabled due to the propensity for lategame mass explosions. - K */
        // make_dripping(rnd(12), obj->otyp, obj->corpsenm);
    } else {
        tx = mon->mx, ty = mon->my;
        /* sometimes it hits the saddle */
        if (((mon->misc_worn_check & W_SADDLE)
             && (saddle = which_armor(mon, W_SADDLE)))
            && (!rn2(10)
                || (obj->otyp == POT_WATER
                    && ((rnl(10) > 7 && obj->cursed)
                        || (rnl(10) < 4 && obj->blessed) || !rn2(3)))))
            hit_saddle = TRUE;
        /* distance = distu(tx, ty); */
        if (!cansee(tx, ty)) {
            Soundeffect(se_potion_crash_and_break, 60);
            pline("Crash!");
        } else {
            char *mnam = mon_nam(mon);
            char buf[BUFSZ];

            if (hit_saddle && saddle) {
                Sprintf(buf, "%s saddle",
                        s_suffix(x_monnam(mon, ARTICLE_THE, (char *) 0,
                                          (SUPPRESS_IT | SUPPRESS_SADDLE),
                                          FALSE)));
            } else if (has_head(mon->data)) {
                Sprintf(buf, "%s %s", s_suffix(mnam),
                        (gn.notonhead ? "body" : "head"));
            } else {
                Strcpy(buf, mnam);
            }
            Soundeffect(se_potion_crash_and_break, 60);
            pline_The("%s crashes on %s and breaks into shards.", botlnam,
                      buf);
        }
        if (rn2(5) && mon->mhp > 1 && !hit_saddle)
            mon->mhp--;
        make_mdripping(mon, (obj->otyp == POT_BLOOD) ? (-1 * obj->corpsenm) : obj->otyp);
    }

    /* oil doesn't instantly evaporate; Neither does a saddle hit */
    #if 0
    if (obj->otyp != POT_OIL && !hit_saddle && cansee(tx, ty))
        pline("%s.", Tobjnam(obj, "evaporate"));
    #endif

    if (isyou) {
        switch (obj->otyp) {
        case POT_DYE:
            if (has_odye(obj)) {
                for (struct obj *otmp = gi.invent; otmp; otmp = otmp->nobj) {
                    dye_obj(otmp, ODYE(obj), your_fault);
                }
            }
            if (!Blind && HInvis) {
                You("are no longer invisible.");
            }
            set_itimeout(&HInvis, 0);
            break;
        case POT_OIL:
            if (obj->lamplit)
                explode_oil(obj, u.ux, u.uy);
            break;
        case POT_POLYMORPH:
            You_feel("a little %s.", Hallucination ? "normal" : "strange");
            if (!Unchanging && !Antimagic)
                polyself(POLY_NOFLAGS);
            break;
        case POT_ACID:
            if (!Acid_resistance) {
                int dmg;

                pline("This burns%s!",
                      obj->blessed ? " a little"
                                   : obj->cursed ? " a lot" : "");
                dmg = d(obj->cursed ? 2 : 1, obj->blessed ? 4 : 8);
                losehp(Maybe_Adjust_Phys(dmg, STRANGE_OBJECT),
                        "tonic of acid", KILLED_BY_AN);
            }
            break;
        case POT_ALKAHEST:
            if (!Acid_resistance) {
                int dmg;
                pline("You are melting!");
                dmg = d(obj->cursed ? 4 : 6, obj->blessed ? 8 : 4);
                losehp(dmg, "alkahest", KILLED_BY);
            }
            break;
        case POT_BLOOD: {
            char buf[BUFSZ];
            blood_data = &mons[obj->corpsenm < LOW_PM ? PM_HUMAN : obj->corpsenm];
            if (touch_petrifies(blood_data) && !Stone_resistance) {
                Sprintf(buf, "being doused in %s blood", pmname(blood_data, MALE));
                instapetrify(buf);
            }
            break;
        }
        default:
            nocall = TRUE;
            break;
        }
    } else if (hit_saddle && saddle) {
        char *mnam, buf[BUFSZ], saddle_glows[BUFSZ];
        boolean affected = FALSE;
        boolean useeit = !Blind && canseemon(mon) && cansee(tx, ty);

        mnam = x_monnam(mon, ARTICLE_THE, (char *) 0,
                        (SUPPRESS_IT | SUPPRESS_SADDLE), FALSE);
        Sprintf(buf, "%s", upstart(s_suffix(mnam)));

        switch (obj->otyp) {
        case POT_WATER:
            Snprintf(saddle_glows, sizeof(saddle_glows), "%s %s",
                     buf, aobjnam(saddle, "glow"));
            affected = H2Opotion_dip(obj, saddle, useeit, saddle_glows);
            break;
        case POT_POLYMORPH:
            /* Do we allow the saddle to polymorph? */
            break;
        }
        if (useeit && !affected)
            pline("%s %s wet.", buf, aobjnam(saddle, "get"));
    } else {
        potionhit_effects(mon, obj, your_fault);
    }

    /* potions splatter */
    potion_splatter(tx, ty, obj->otyp, obj->corpsenm);
    potion_fumigate(tx, ty, obj);
    if (obj->dknown && !nocall && cansee(tx, ty))
        trycall(obj);

    if (*u.ushops && obj->unpaid) {
        struct monst *shkp = shop_keeper(*in_rooms(u.ux, u.uy, SHOPBASE));

        /* neither of the first two cases should be able to happen;
           only the hero should ever have an unpaid item, and only
           when inside a tended shop */
        if (!shkp) /* if shkp was killed, unpaid ought to cleared already */
            obj->unpaid = 0;
        else if (svc.context.mon_moving) /* obj thrown by monster */
            subfrombill(obj, shkp);
        else /* obj thrown by hero */
            (void) stolen_value(obj, u.ux, u.uy, (boolean) shkp->mpeaceful,
                                FALSE);
    }
    obfree(obj, (struct obj *) 0);
}

/* vapors are inhaled or get in your eyes */
void
potionbreathe(struct obj *obj)
{
    int i, ii, isdone, kn = 0;
    boolean cureblind = FALSE;
    unsigned already_in_use = obj->in_use;

    /* potion of unholy water might be wielded; prevent
       you_were() -> drop_weapon() from dropping it so that it
       remains in inventory where our caller expects it to be */
    obj->in_use = 1;

    /* wearing a wet towel protects both eyes and breathing, even when
       the breath effect might be beneficial; we still pass down to the
       naming opportunity in case potion was thrown at hero by a monster */
    switch (Half_gas_damage ? TOWEL : obj->otyp) {
    case TOWEL:
        pline("Some vapor passes harmlessly around you.");
        break;
    case POT_RESTORE_ABILITY:
    case POT_GAIN_ABILITY:
        if (obj->cursed) {
            if (!breathless(gy.youmonst.data)) {
                Norep("Ulch!  That potion smells terrible!");
            } else if (haseyes(gy.youmonst.data)) {
                const char *eyes = body_part(EYE);

                if (eyecount(gy.youmonst.data) != 1)
                    eyes = makeplural(eyes);
                Your("%s %s!", eyes, vtense(eyes, "sting"));
            }
            break;
        } else {
            Norep("You feel pretty good.");
            i = rn2(A_MAX); /* start at a random point */
            for (isdone = ii = 0; !isdone && ii < A_MAX; ii++) {
                if (ABASE(i) < AMAX(i)) {
                    ABASE(i)++;
                    /* only first found if not blessed */
                    isdone = !(obj->blessed);
                    disp.botl = TRUE;
                }
                if (++i >= A_MAX)
                    i = 0;
            }
        }
        break;
    case POT_FULL_HEALING:
full_heal_breathe:
        if (Upolyd && u.mh < u.mhmax)
            u.mh++, disp.botl = TRUE;
        if (u.uhp < u.uhpmax)
            u.uhp++, disp.botl = TRUE;
        cureblind = TRUE;
        FALLTHROUGH;
        /*FALLTHRU*/
    case POT_EXTRA_HEALING:
        if (Upolyd && u.mh < u.mhmax)
            u.mh++, disp.botl = TRUE;
        if (u.uhp < u.uhpmax)
            u.uhp++, disp.botl = TRUE;
        if (!obj->cursed)
            cureblind = TRUE;
        FALLTHROUGH;
        /*FALLTHRU*/
    case POT_HEALING:
        if (Upolyd && u.mh < u.mhmax)
            u.mh++, disp.botl = TRUE;
        if (u.uhp < u.uhpmax)
            u.uhp++, disp.botl = TRUE;
        if (obj->blessed)
            cureblind = TRUE;
        if (cureblind) {
            make_blinded(0L, !u.ucreamed);
            make_deaf(0L, TRUE);
        }
        Norep("You feel a bit better.");
        exercise(A_CON, TRUE);
        break;
    case POT_SICKNESS:
        if (how_resistant(POISON_RES))
            goto full_heal_breathe;
        if (!Role_if(PM_HEALER)) {
            if (Upolyd) {
                if (u.mh <= 5)
                    u.mh = 1;
                else
                    u.mh -= 5;
            } else {
                if (u.uhp <= 5)
                    u.uhp = 1;
                else
                    u.uhp -= 5;
            }
            Norep("You feel sick.");
            disp.botl = TRUE;
            exercise(A_CON, FALSE);
        } else {
            Norep("It smells gross.");
        }
        break;
    case POT_HALLUCINATION:
        (void) make_hallucinated(itimeout_incr(HHallucination,
                                           rn1(5, 5)),
                             TRUE, 0L);
        break;
    case POT_HONEY:
        if (Upolyd && u.mh < u.mhmax)
            u.mh++, disp.botl = TRUE;
        if (u.uhp < u.uhpmax)
            u.uhp++, disp.botl = TRUE;
        Norep("Something smells sweet.");
        break;
    case POT_DYE:
        Norep("The air is cloying.");
        break;
    case POT_CONFUSION:
    case POT_BOOZE:
        if (!Confusion)
            You_feel("somewhat dizzy.");
        make_confused(itimeout_incr(HConfusion, rnd(5)), FALSE);
        break;
    case POT_INVISIBILITY:
        if (!Blind && !Invis) {
            kn++;
            Norep("For an instant you %s!",
                  See_invisible ? "could see right through yourself"
                                : "couldn't see yourself");
        }
        break;
    case POT_PARALYSIS:
        kn++;
        if (!Free_action) {
            Norep("%s seems to be holding you.", Something);
            nomul(-rnd(5));
            gm.multi_reason = "frozen by a tonic";
            gn.nomovemsg = You_can_move_again;
            exercise(A_DEX, FALSE);
        } else
            Norep("You stiffen momentarily.");
        break;
    case POT_SLEEPING:
        kn++;
        if (!Free_action && how_resistant(SLEEP_RES) < 100) {
            Norep("You feel rather tired.");
            nomul(-resist_reduce(rnd(5), SLEEP_RES));
            gm.multi_reason = "sleeping off a magical draught";
            gn.nomovemsg = You_can_move_again;
            exercise(A_DEX, FALSE);
        } else {
            Norep("You yawn.");
            monstseesu(M_SEEN_SLEEP);
        }
        break;
    case POT_SPEED:
        if (!Fast)
            Norep("Your knees seem more flexible now.");
        incr_itimeout(&HFast, rnd(5));
        exercise(A_DEX, TRUE);
        break;
    case POT_BLINDNESS:
        if (!Blind && !Unaware) {
            kn++;
            pline("It suddenly gets dark.");
        }
        make_blinded(itimeout_incr(BlindedTimeout, rnd(5)), FALSE);
        if (!Blind && !Unaware)
            Your1(vision_clears);
        break;
    case POT_TELEPORTITIS:
        tele();
        break;
    case POT_BLOOD:
        if (olfaction(gy.youmonst.data))
            Norep("You catch a whiff of iron.");
        break;
    case POT_HAZARDOUS_WASTE:
        if (olfaction(gy.youmonst.data))
            Norep("It smells like gas.");
        break;
    case POT_WATER:
        if (u.umonnum == PM_GREMLIN) {
            (void) split_mon(&gy.youmonst, (struct monst *) 0);
        } else if (ismnum(u.ulycn)) {
            /* vapor from [un]holy water will trigger
               transformation but won't cure lycanthropy */
            if (obj->blessed && gy.youmonst.data == &mons[u.ulycn])
                you_unwere(FALSE);
            else if (obj->cursed && !Upolyd)
                you_were();
        }
        break;
    case POT_POLYMORPH:
        if (!Antimagic)
            peffect_polymorph(obj);
        break;
    case POT_ALKAHEST:
    case POT_ACID: {
        int dmg = rnd((obj->otyp == POT_ACID) ? 8 : 16);
        if (!Acid_resistance && !u.uinvulnerable) {
            You("are dissolving!");
            losehp(dmg, "acidic vapors", KILLED_BY);
        }
        break;
    }
    case POT_FRUIT_JUICE:
    case POT_SEE_INVISIBLE:
        if (olfaction(gy.youmonst.data))
            Norep("It smells like %s.", makeplural(fruitname(FALSE)));
        break;
    case POT_OIL:
        if (olfaction(gy.youmonst.data))
            Norep("It smells like machinery.");
        break;
    case POT_GAIN_LEVEL:
        if (obj->cursed) {
            /* TODO: Implement this with a schedule_goto so the game doesn't panic */
            Norep("You feel uneasy.");
        } else {
            Norep("Smells like experience.");
            more_experienced(1, 0);
            newexplevel();
        }
        break;
    case POT_GAIN_ENERGY:
        Norep("You feel mildly energized.");
        u.uen++;
        if (u.uen > u.uenmax) u.uen = u.uenmax;
        break;
    case POT_LEVITATION:
        Norep("You feel mildly light-headed.");
        if (!rn2(10)) peffect_levitation(obj);
        break;
    case POT_MONSTER_DETECTION:
    case POT_OBJECT_DETECTION:
        Norep("You feel your awareness expanding.");
        break;
    }

    if (!already_in_use)
        obj->in_use = 0;
    /* note: no obfree() -- that's our caller's responsibility */
    if (obj->dknown) {
        if (kn)
            makeknown(obj->otyp);
        else
            trycall(obj);
    }
    return;
}

void
mpotionbreathe(struct obj *obj, struct monst *mtmp, boolean heros_fault)
{
    boolean cansee = canseemon(mtmp);
    boolean harmless = TRUE;
    switch (obj->otyp) {
    case POT_WATER:
        if (obj->cursed || obj->blessed)
            harmless = FALSE;
        potionhit_effects(mtmp, obj, heros_fault);
        break;
    case POT_CONFUSION:
    case POT_BOOZE:
    case POT_SLEEPING:
    case POT_BLOOD:
    case POT_BLINDNESS:
        harmless = FALSE;
        FALLTHROUGH;
        /*FALLTHRU*/
    case POT_FULL_HEALING:
    case POT_EXTRA_HEALING:
    case POT_HEALING:
    case POT_INVISIBILITY:
    case POT_RESTORE_ABILITY:
    case POT_GAIN_ABILITY:
    case POT_POLYMORPH:
    case POT_SPEED:
    case POT_TELEPORTITIS:
        potionhit_effects(mtmp, obj, heros_fault);
        break;
    case POT_DYE:
        harmless = TRUE;
        break;
    case POT_HAZARDOUS_WASTE:
        harmless = FALSE; /* monsters know what this means... */
        break;
    case POT_ALKAHEST:
    case POT_ACID:
        if (!resists_acid(mtmp)) {
            harmless = FALSE;
            mtmp->mhp -= rnd((obj->otyp == POT_ACID) ? 8 : 16);
            if (mtmp->mhp <= 0)
                monkilled(mtmp, "", AD_ACID);
        }
        break;
    case POT_GAIN_ENERGY:
        if (cansee)
            Norep("%s looks more energetic.", Monnam(mtmp));
        if (mtmp->mspec_used)
            mtmp->mspec_used--;
        break;
    case POT_PARALYSIS:
        if (mtmp->mcanmove) {
            /* using potionhit would be too powerful */
            paralyze_monst(mtmp, rnd(5));
        }
        break;
    case POT_SICKNESS:
        if (mtmp->data != &mons[PM_HEALER]
            && mtmp->data != &mons[PM_HIPPOCRATES]) {
            if (mtmp->mhp <= 5) mtmp->mhp = 1;
            else (mtmp->mhp -= 5);
        }
        if (cansee)
            pline_mon(mtmp, "%s looks sick.", Monnam(mtmp));
        break;
    case POT_GAIN_LEVEL:
        if (obj->cursed) {
            if (Can_rise_up(mtmp->mx, mtmp->my, &u.uz)) {
                int tolev = depth(&u.uz) - 1;
                d_level tolevel;
                get_level(&tolevel, tolev);
                /* insurance against future changes... */
                if (on_level(&tolevel, &u.uz))
                    break;
                if (cansee) {
                    pline_mon(mtmp, "%s rises up, through the %s!",
                              Monnam(mtmp),
                              ceiling(mtmp->mx, mtmp->my));
                }
                migrate_to_level(mtmp, ledger_no(&tolevel), MIGR_RANDOM,
                                 (coord *) 0);
            } else {
                if (cansee) {
                    pline_mon(mtmp, "%s looks uneasy.", Monnam(mtmp));
                }
            }
        } else {
            grow_up(mtmp, (struct monst *) 0);
        }
        break;
    /*
    case POT_FRUIT_JUICE:
    case POT_SEE_INVISIBLE:
    case POT_OIL:
    case POT_MONSTER_DETECTION:
    case POT_OBJECT_DETECTION:
    */
    default:
        break;
    }
    if (heros_fault && !harmless)
        setmangry(mtmp, FALSE);
    return;
}

/* returns the potion type when o1 is dipped in o2 */
staticfn short
mixtype(struct obj *o1, struct obj *o2)
{
    int o1typ = o1->otyp, o2typ = o2->otyp;

    /* cut down on the number of cases below */
    if (o1->oclass == POTION_CLASS
        && (o2typ == POT_GAIN_LEVEL || o2typ == POT_GAIN_ENERGY
            || o2typ == POT_HEALING || o2typ == POT_EXTRA_HEALING
            || o2typ == POT_FULL_HEALING || o2typ == POT_ENLIGHTENMENT
            || o2typ == POT_FRUIT_JUICE || o2typ == POT_BLOOD
            || o2typ == POT_HAZARDOUS_WASTE)) {
        /* swap o1 and o2 */
        o1typ = o2->otyp;
        o2typ = o1->otyp;
    }

    /* Blood is generally unreactive */
    if (o2->oclass == POTION_CLASS
        && o1->otyp == POT_BLOOD)
        return POT_BLOOD;

    /* Dipping anything in hazardous waste does not make it less hazardous.
       The potion has probably already exploded before this point, however. */
    if (o2->oclass == POTION_CLASS
        && o1->otyp == POT_HAZARDOUS_WASTE)
        return POT_HAZARDOUS_WASTE;

    switch (o1typ) {
    case POT_HEALING:
        if (o2typ == POT_SPEED)
            return POT_EXTRA_HEALING;
        FALLTHROUGH;
        /*FALLTHRU*/
    case POT_EXTRA_HEALING:
    case POT_FULL_HEALING:
        if (o2typ == POT_GAIN_LEVEL || o2typ == POT_GAIN_ENERGY)
            return (o1typ == POT_HEALING) ? POT_EXTRA_HEALING
                   : (o1typ == POT_EXTRA_HEALING) ? POT_FULL_HEALING
                     : POT_GAIN_ABILITY;
        FALLTHROUGH;
        /*FALLTHRU*/
    case UNICORN_HORN:
        switch (o2typ) {
        case POT_SICKNESS:
            return POT_FRUIT_JUICE;
        case POT_HALLUCINATION:
        case POT_BLINDNESS:
        case POT_CONFUSION:
        case POT_BLOOD:
        case POT_HAZARDOUS_WASTE:
            return POT_WATER;
        }
        break;
    case AMETHYST: /* "a-methyst" == "not intoxicated" */
        if (o2typ == POT_BOOZE)
            return POT_FRUIT_JUICE;
        break;
    case POT_GAIN_LEVEL:
    case POT_GAIN_ENERGY:
        switch (o2typ) {
        case POT_CONFUSION:
            return (rn2(3) ? POT_BOOZE : POT_ENLIGHTENMENT);
        case POT_HEALING:
            return POT_EXTRA_HEALING;
        case POT_EXTRA_HEALING:
            return POT_FULL_HEALING;
        case POT_FULL_HEALING:
            return POT_GAIN_ABILITY;
        case POT_FRUIT_JUICE:
            return POT_SEE_INVISIBLE;
        case POT_BOOZE:
            return POT_HALLUCINATION;
        }
        break;
    case POT_FRUIT_JUICE:
        switch (o2typ) {
        case POT_SICKNESS:
            return POT_SICKNESS;
        case POT_ENLIGHTENMENT:
        case POT_SPEED:
            return POT_BOOZE;
        case POT_GAIN_LEVEL:
        case POT_GAIN_ENERGY:
            return POT_SEE_INVISIBLE;
        }
        break;
    case POT_ENLIGHTENMENT:
        switch (o2typ) {
        case POT_LEVITATION:
            if (rn2(3))
                return POT_GAIN_LEVEL;
            break;
        case POT_FRUIT_JUICE:
            return POT_BOOZE;
        case POT_BOOZE:
            return POT_CONFUSION;
        }
        break;
    }

    /* MRKR: Extra alchemical effects. */

	if (o2->otyp == POT_ACID && o1->oclass == GEM_CLASS)
	    return mix_gem(o1);
    return STRANGE_OBJECT;
}

/* getobj callback for object to be dipped (not the thing being dipped into,
 * that uses drink_ok) */
staticfn int
dip_ok(struct obj *obj)
{
    if (!obj)
        return GETOBJ_DOWNPLAY;

    /* dipping gold isn't currently implemented */
    if (obj->oclass == COIN_CLASS)
        return GETOBJ_EXCLUDE;

    if (inaccessible_equipment(obj, (const char *) 0, FALSE))
        return GETOBJ_EXCLUDE_INACCESS;

    return GETOBJ_SUGGEST;
}

/* getobj callback for object to be dipped when hero has slippery hands */
staticfn int
dip_hands_ok(struct obj *obj)
{
    if (!obj && (Glib && can_reach_floor(FALSE)))
        return GETOBJ_SUGGEST;

    return dip_ok(obj);
}

/* call hold_another_object() to deal with a transformed potion; its weight
   won't have changed but it might require an extra slot that isn't available
   or it might merge into some other carried stack */
staticfn void
hold_potion(
    struct obj *potobj,
    const char *drop_fmt, const char *drop_arg,
    const char *hold_msg)
{
    int cap = near_capacity(),
        save_pickup_burden = flags.pickup_burden;

    /* prevent a drop due to current setting of the 'pickup_burden' option */
    if (flags.pickup_burden < cap)
        flags.pickup_burden = cap;
    /* remove from inventory after calculating near_capacity() */
    obj_extract_self(potobj);
    /* re-insert into inventory, possibly merging with compatible stack */
    potobj = hold_another_object(potobj, drop_fmt, drop_arg, hold_msg);
    nhUse(potobj);
    flags.pickup_burden = save_pickup_burden;
    update_inventory();
    return;
}

/* #dip command - get item to dip, then get potion to dip it into;
   precede with 'm' to bypass fountain, pool, or sink at hero's spot */
int
dodip(void)
{
    static const char Dip_[] = "Dip ";
    struct obj *potion, *obj;
    char qbuf[QBUFSZ], obuf[QBUFSZ];
    const char *shortestname; /* last resort obj name for prompt */
    uchar here = levl[u.ux][u.uy].typ;
    boolean is_hands, at_pool = is_pool(u.ux, u.uy),
            at_fountain = IS_FOUNTAIN(here), at_sink = IS_SINK(here),
            at_mud = has_coating(u.ux, u.uy, COAT_MUD),
            at_puddle = (has_coating(u.ux, u.uy, COAT_POTION)
                            || has_coating(u.ux, u.uy, COAT_BLOOD)),
            at_mold = (has_coating(u.ux, u.uy, COAT_FUNGUS)),
            at_here = (!iflags.menu_requested
                       && (at_pool || at_fountain || at_sink
                            || at_mud || at_puddle || at_mold));

    obj = getobj("dip", at_here ? dip_hands_ok : dip_ok, GETOBJ_PROMPT);
    if (!obj)
        return ECMD_CANCEL;
    if (inaccessible_equipment(obj, "dip", FALSE))
        return ECMD_OK;

    is_hands = (obj == &pseudoobj[pseudo_hands] || Is_pseudoobj(obj));
    shortestname = (is_hands || is_plural(obj) || pair_of(obj)) ? "them"
                                                                : "it";
    drink_ok_extra = 0;
    /*
     * Bypass safe_qbuf() since it doesn't handle varying suffix without
     * an awful lot of support work.  Format the object once, even though
     * the fountain and pool prompts offer a lot more room for it.
     * 3.6.0 used thesimpleoname() unconditionally, which posed no risk
     * of buffer overflow but drew bug reports because it omits user-
     * supplied type name.
     * getobj: "What do you want to dip <the object> into? [xyz or ?*] "
     */
    if (is_hands) {
        Snprintf(obuf, sizeof obuf, "your %s", makeplural(body_part(HAND)));
    } else {
        Strcpy(obuf, short_oname(obj, doname, thesimpleoname,
                                 /* 128 - (24 + 54 + 1) leaves 49 for
                                    <object> */
                                 QBUFSZ - sizeof "What do you want to dip\
 into? [abdeghjkmnpqstvwyzBCEFHIKLNOQRTUWXZ#-# or ?*] "));
    }

    /* preceding #dip with 'm' skips the possibility of dipping into pools,
       fountains, and sinks plus the extra prompting which those entail */
    if (!iflags.menu_requested) {
        /* Is there a fountain to dip into here? */
        if (u.uswallow && u.ustuck && acidic(u.ustuck->data)) {
            Snprintf(qbuf, sizeof(qbuf), "%s%s into your surroundings?", Dip_,
                     flags.verbose ? obuf : shortestname);
            if (y_n(qbuf) == 'y') {
                if (obj->oclass == POTION_CLASS && obj->otyp != POT_ACID) {
                    pline("KABOOM!");
                    useupall(obj);
                    losehp(d(10, 10), /* not physical damage */
                        "creativity in a confined space", KILLED_BY_AN);
                    if (u.uswallow)
                        expels(u.ustuck, u.ustuck->data, TRUE);
                } else {
                    acid_damage(obj);
                }
                return ECMD_TIME;
            }
            ++drink_ok_extra;
        } else if (!can_reach_floor(FALSE)) {
            ; /* can't dip something into fountain or pool if can't reach */
        } else if (at_fountain) {
            Snprintf(qbuf, sizeof(qbuf), "%s%s into the fountain?", Dip_,
                     flags.verbose ? obuf : shortestname);
            /* "Dip <the object> into the fountain?" */
            if (y_n(qbuf) == 'y') {
                if (!is_hands)
                    obj->pickup_prev = 0;
                dipfountain(obj);
                return ECMD_TIME;
            }
            ++drink_ok_extra;
        } else if (at_sink) {
            Snprintf(qbuf, sizeof(qbuf), "%s%s into the sink?", Dip_,
                     flags.verbose ? obuf : shortestname);
            if (y_n(qbuf) == 'y') {
                if (!is_hands)
                    obj->pickup_prev = 0;
                dipsink(obj);
                return ECMD_TIME;
            }
            ++drink_ok_extra;
        } else if (at_pool) {
            const char *pooltype = waterbody_name(u.ux, u.uy);

            Snprintf(qbuf, sizeof(qbuf), "%s%s into the %s?", Dip_,
                     flags.verbose ? obuf : shortestname, pooltype);
            /* "Dip <the object> into the {pool, moat, &c}?" */
            if (y_n(qbuf) == 'y') {
                if (Levitation) {
                    floating_above(pooltype);
                } else if (u.usteed && !is_swimmer(u.usteed->data)
                           && P_SKILL(P_RIDING) < P_BASIC) {
                    rider_cant_reach(); /* not skilled enough to reach */
                } else if (is_hands || obj == uarmg) {
                    if (!is_hands)
                        obj->pickup_prev = 0;
                    (void) wash_hands();
                } else if (obj->otyp == BOTTLE) {
                    You("fill %s in the %s.", yobjnam(obj, (const char *) 0), pooltype);
                    poly_obj(obj, POT_WATER);
                    update_inventory();
                } else {
                    obj->pickup_prev = 0;
                    if (obj->otyp == POT_ACID)
                        obj->in_use = 1;
                    if (water_damage(obj, 0, TRUE) != ER_DESTROYED
                        && obj->in_use)
                        useup(obj);
                }
                return ECMD_TIME;
            }
            ++drink_ok_extra;
        } else if (at_mud) {
            Snprintf(qbuf, sizeof(qbuf), "%s%s into the mud?", Dip_,
                     flags.verbose ? obuf : shortestname);
            if (y_n(qbuf) == 'y') {
                if (Levitation) {
                    floating_above("the mud");
                } if (obj->otyp == UNICORN_HORN) {
                    if (Blind) {
                        pline("The mud thins.");
                    } else {
                        pline("The mud transforms into pure water.");
                    }
                    remove_coating(u.ux, u.uy, COAT_MUD);
                    if (IS_SUBMASKABLE(levl[u.ux][u.uy].typ)
                        && levl[u.ux][u.uy].submask == SM_DIRT)
                        levl[u.ux][u.uy].submask = STONE;
                    add_coating(u.ux, u.uy, COAT_POTION, POT_WATER);
                } else {
                    pline("You get %s muddy.", flags.verbose ? obuf : shortestname);
                }
                return ECMD_TIME;
            }
            ++drink_ok_extra;
        } else if (at_puddle) {
            Snprintf(qbuf, sizeof(qbuf), "%s%s into the liquid here?", Dip_,
                     flags.verbose ? obuf : shortestname);
            if (y_n(qbuf) == 'y') {
                if (Is_container(obj) || obj->oclass == POTION_CLASS
                    || obj->otyp == BOTTLE || obj->otyp == OIL_LAMP
                    || obj->otyp == MAGIC_LAMP || obj->otyp == LANTERN) {
                    pline("The liquid here is too thinly distributed to fill a container with.");
                } else if (obj->oclass == GEM_CLASS) {
                    floor_alchemy(u.ux, u.uy, obj->otyp);
                } else {
                    pline("The liquid here is spread too thin for things to get interesting...");
                }
                return ECMD_TIME;
            }
            ++drink_ok_extra;
        } else if (at_mold) {
            struct monst fakemon = cg.zeromonst;
            Snprintf(qbuf, sizeof(qbuf), "%s%s into the fungus here?", Dip_,
                     flags.verbose ? obuf : shortestname);
            if (y_n(qbuf) == 'y') {
                You("dip %s in the %s.",
                    flags.verbose ? obuf : shortestname,
                    pmname(&mons[levl[u.ux][u.uy].pindex], MALE));
                set_mon_data(&fakemon, &mons[levl[u.ux][u.uy].pindex]); 
                passive_obj(&fakemon, obj, (struct attack *) 0);
                return ECMD_TIME;
            }
            ++drink_ok_extra;
        }
    }

    /* "What do you want to dip <the object> into? [xyz or ?*] " */
    Snprintf(qbuf, sizeof qbuf, "dip %s into",
             flags.verbose ? obuf : shortestname);
    potion = getobj(qbuf, drink_ok, GETOBJ_NOFLAGS);
    if (!potion)
        return ECMD_CANCEL;
    return potion_dip(obj, potion);
}

/* #altdip - #dip with "what to dip?" and "what to dip it into?" asked
   in the opposite order; ignores floor water; used for context-sensitive
   inventory item-action: the potion has already been selected and is in
   cmdq ready to answer the first getobj() prompt */
int
dip_into(void)
{
    struct obj *obj, *potion;
    char qbuf[QBUFSZ];

    if (!cmdq_peek(CQ_CANNED)) {
        impossible("dip_into: where is potion?");
        return ECMD_FAIL;
    }
    /* note: drink_ok() callback for quaffing is also used to validate
       a potion to dip into */
    drink_ok_extra = 0; /* affects drink_ok(): haven't been asked about and
                         * declined to use a floor feature like a fountain */
    potion = getobj("dip", drink_ok, GETOBJ_NOFLAGS);
    if (!potion || potion->oclass != POTION_CLASS)
        return ECMD_CANCEL;

    /* "What do you want to dip into <the potion>? [abc or ?*] " */
    Snprintf(qbuf, sizeof qbuf, "dip into %s%s",
             is_plural(potion) ? "one of " : "", thesimpleoname(potion));
    obj = getobj(qbuf, dip_ok, GETOBJ_PROMPT);
    if (!obj)
        return ECMD_CANCEL;
    if (inaccessible_equipment(obj, "dip", FALSE))
        return ECMD_OK;
    return potion_dip(obj, potion);
}

staticfn void
poof(struct obj *potion)
{
    if (potion->dknown)
        trycall(potion);
    useup(potion);
}

/* do dipped potion(s) explode? */
staticfn boolean
dip_potion_explosion(struct obj *obj, int dmg)
{
    if (obj->cursed || obj->otyp == POT_ACID || obj->otyp == POT_HAZARDOUS_WASTE
        || (obj->otyp == POT_OIL && obj->lamplit)
        || !rn2((uarmc && uarmc->otyp == ALCHEMY_SMOCK) ? 30 : 10)) {
        /* it would be better to use up the whole stack in advance
           of the message, but we can't because we need to keep it
           around for potionbreathe() [and we can't set obj->in_use
           to 'amt' because that's not implemented] */
        obj->in_use = 1;
        pline("%sThey explode!", !Deaf ? "BOOM!  " : "");
        wake_nearto(u.ux, u.uy, (BOLT_LIM + 1) * (BOLT_LIM + 1));
        exercise(A_STR, FALSE);
        if (!breathless(gy.youmonst.data) || haseyes(gy.youmonst.data))
            potionbreathe(obj);
        useupall(obj);
        if (!(ublindf && ublindf->otyp == TINKER_GOGGLES)) {
            losehp(dmg, /* not physical damage */
                "alchemic blast", KILLED_BY_AN);
        } else {
            pline("Your %s protects you from the blast.",
                    Hallucination ? "eyewear" : "lab safety");
        }
        losehp(dmg, /* not physical damage */
               "alchemic blast", KILLED_BY_AN);
        return TRUE;
    }
    return FALSE;
}

/* called by dodip() or dip_into() after obj and potion have been chosen */
staticfn int
potion_dip(struct obj *obj, struct obj *potion)
{
    struct obj *singlepotion;
    char qbuf[QBUFSZ];
    short mixture;

    if (potion == obj && potion->quan == 1L) {
        pline("That is a potion bottle, not a Klein bottle!");
        return ECMD_OK;
    }
    if (Is_pseudoobj(obj)) {
        if (obj == &pseudoobj[pseudo_hands]) {
            You("can't fit your %s into the mouth of the bottle!",
                body_part(HAND));
            return ECMD_OK;
        } else {
            impossible("Unexpected non-hands pseudoobj in %s() %d", __func__,
                       __LINE__);
            return ECMD_TIME;
        }
    }
    obj->pickup_prev = 0; /* no longer 'recently picked up' */
    potion->in_use = TRUE; /* assume it will be used up */
    if (potion->otyp == POT_WATER) {
        boolean useeit = !Blind || (obj == ublindf && Blindfolded_only);
        const char *obj_glows = Yobjnam2(obj, "glow");

        if (H2Opotion_dip(potion, obj, useeit, obj_glows)) {
            poof(potion);
            return ECMD_TIME;
        }
    } else if (obj->otyp == POT_POLYMORPH || potion->otyp == POT_POLYMORPH) {
        /* some objects can't be polymorphed */
        if (obj_unpolyable(obj->otyp == POT_POLYMORPH ? potion : obj)) {
            pline1(nothing_happens);
        } else {
            short save_otyp = obj->otyp;

            /* KMH, conduct */
            if (!u.uconduct.polypiles++)
                livelog_printf(LL_CONDUCT, "polymorphed %s first item",
                               uhis());

            obj = poly_obj(obj, STRANGE_OBJECT);

            /*
             * obj might be gone:
             *  poly_obj() -> set_wear() -> Amulet_on() -> useup()
             * if obj->otyp is worn amulet and becomes AMULET_OF_CHANGE.
             */
            if (!obj) {
                makeknown(POT_POLYMORPH);
                return ECMD_TIME;
            } else if (obj->otyp != save_otyp) {
                makeknown(POT_POLYMORPH);
                useup(potion);
                prinv((char *) 0, obj, 0L);
                return ECMD_TIME;
            } else {
                pline1(nothing_seems_to_happen);
                poof(potion);
                return ECMD_TIME;
            }
        }
        potion->in_use = FALSE; /* didn't go poof */
        return ECMD_TIME;
    } else if (potion->otyp == POT_ALKAHEST
                && obj->oclass != POTION_CLASS
                && !is_ascension_obj(obj)) {
        pline("%s dissolves!", The(xname(obj)));
        useup(obj);
        poof(potion);
        return ECMD_TIME;
    } else if (potion->otyp == POT_DYE) {
        if (!objects[potion->otyp].oc_name_known) {
            pline("Suddenly, the %s turns %s.",
                    simpleonames(obj), dye_to_name(potion));
        } else {
            You("dye the %s %s.", simpleonames(obj), dye_to_name(potion));
        }
        dye_obj(obj, ODYE(potion), TRUE);
        poof(potion);
        update_inventory();
        return ECMD_TIME;
    } else if (obj->oclass == POTION_CLASS && obj->otyp != potion->otyp) {
        int amt = (int) obj->quan;
        boolean magic;

        mixture = mixtype(obj, potion);

        magic = (mixture != STRANGE_OBJECT) ? objects[mixture].oc_magic
            : (objects[obj->otyp].oc_magic || objects[potion->otyp].oc_magic);
        Strcpy(qbuf, "The"); /* assume full stack */
        if (amt > (obj->odiluted ? 2 : magic ? 3 : 7)) {
            /* Trying to dip multiple potions will usually affect only a
               subset; pick an amount between 3 and 8, inclusive, for magic
               potion result, between 7 and N for non-magic. If diluted
               potions are being dipped, only two are affected; this is a
               balance fix to prevent cheap mass alchemy of the (very
               common) potion of healing into the (very valuable) potion of
               full healing, whilst permitting both healing->extra healing
               and extra healing->full healing. */
            if (obj->odiluted)
                amt = 2;
            else if (magic)
                amt = rnd(min(amt, 8) - (3 - 1)) + (3 - 1); /* 1..6 + 2 */
            else
                amt = rnd(amt - (7 - 1)) + (7 - 1); /* 1..(N-6) + 6 */

            if ((long) amt < obj->quan) {
                obj = splitobj(obj, (long) amt);
                Sprintf(qbuf, "%ld of the", obj->quan);
            }
        }
        /* [N of] the {obj(s)} mix(es) with [one of] {the potion}... */
        pline("%s %s %s with %s%s...", qbuf, simpleonames(obj),
              otense(obj, "mix"), (potion->quan > 1L) ? "one of " : "",
              thesimpleoname(potion));
        /* get rid of 'dippee' before potential perm_invent updates */
        useup(potion); /* now gone */
        /* Mixing potions is dangerous...
           KMH, balance patch -- acid is particularly unstable */
        if (dip_potion_explosion(obj, amt + rnd(9)))
            return ECMD_TIME;

        obj->blessed = obj->cursed = obj->bknown = 0;
        if (Blind || Hallucination)
            obj->dknown = 0;

        if (mixture != STRANGE_OBJECT) {
            obj->otyp = mixture;
        } else {
            struct obj *otmp;

            switch (obj->odiluted ? 1 : rnd(8)) {
            case 1:
                obj->otyp = POT_WATER;
                break;
            case 2:
            case 3:
                obj->otyp = POT_SICKNESS;
                break;
            case 4:
                otmp = mkobj(POTION_CLASS, FALSE);
                obj->otyp = otmp->otyp;
                /* oil uses obj->age field differently from other potions */
                if (obj->otyp == POT_OIL || otmp->otyp == POT_OIL)
                    fixup_oil(obj, otmp);
                obfree(otmp, (struct obj *) 0);
                break;
            default:
                useupall(obj);
                pline_The("mixture %sevaporates.",
                          !Blind ? "glows brightly and " : "");
                return ECMD_TIME;
            }
        }
        obj->odiluted = (obj->otyp != POT_WATER);

        if (obj->otyp == POT_WATER && !Hallucination) {
            pline_The("mixture bubbles%s.", Blind ? "" : ", then clears");
        } else if (!Blind) {
            pline_The("mixture looks %s.",
                      hcolor(OBJ_DESCR(objects[obj->otyp])));
        }

        /* this is required when 'obj' was split off from a bigger stack,
           so that 'obj' will now be assigned its own inventory slot;
           it has a side-effect of merging 'obj' into another compatible
           stack if there is one, so we do it even when no split has
           been made in order to get the merge result for both cases;
           as a consequence, mixing while Fumbling drops the mixture */
        freeinv(obj);
        hold_potion(obj, "You drop %s!", doname(obj), (const char *) 0);
        return ECMD_TIME;
    }

    if (potion->otyp == POT_ACID && obj->otyp == CORPSE
        && obj->corpsenm == PM_LICHEN) {
        pline("%s %s %s around the edges.", The(cxname(obj)),
              otense(obj, "turn"), Blind ? "wrinkled"
                                   : potion->odiluted ? hcolor(NH_ORANGE)
                                     : hcolor(NH_RED));
        potion->in_use = FALSE; /* didn't go poof */
        if (potion->dknown)
            trycall(potion);
        return ECMD_TIME;
    }

    if (potion->otyp == POT_WATER && obj->otyp == TOWEL) {
        pline_The("towel soaks it up!");
        /* wetting towel already done via water_damage() in H2Opotion_dip */
        poof(potion);
        return ECMD_TIME;
    }

    if (is_poisonable(obj)) {
        if (potion->otyp == POT_SICKNESS && !obj->opoisoned) {
            char buf[BUFSZ];

            if (potion->quan > 1L)
                Sprintf(buf, "One of %s", the(xname(potion)));
            else
                Strcpy(buf, The(xname(potion)));
            pline("%s forms a coating on %s.", buf, the(xname(obj)));
            obj->opoisoned = TRUE;
            poof(potion);
            return ECMD_TIME;
        } else if (obj->opoisoned && !permapoisoned(obj)
                   && (potion->otyp == POT_HEALING
                       || potion->otyp == POT_EXTRA_HEALING
                       || potion->otyp == POT_FULL_HEALING)) {
            pline("A coating wears off %s.", the(xname(obj)));
            obj->opoisoned = 0;
            poof(potion);
            return ECMD_TIME;
        }
    }

    if (potion->otyp == POT_ACID) {
        if (erode_obj(obj, 0, ERODE_CORRODE, EF_GREASE | EF_DESTROY) != ER_NOTHING) {
            poof(potion);
            return ECMD_TIME;
        }
    }

    if (potion->otyp == POT_OIL) {
        boolean wisx = FALSE;

        if (potion->lamplit) { /* burning */
            fire_damage(obj, TRUE, u.ux, u.uy);
        } else if (potion->cursed) {
            pline_The("tonic spills and covers your %s with oil.",
                      fingers_or_gloves(TRUE));
            make_glib((int) (Glib & TIMEOUT) + d(2, 10));
        } else if (obj->oclass != WEAPON_CLASS && !is_weptool(obj)) {
            /* the following cases apply only to weapons */
            goto more_dips;
            /* Oil removes rust and corrosion, but doesn't unburn or repair
             * cracks.  Arrows, etc are classed as metallic due to arrowhead
             * material, but dipping in oil shouldn't repair them.
             */
        } else if ((!is_rustprone(obj) && !is_corrodeable(obj))
                   || is_ammo(obj) || (!obj->oeroded && !obj->oeroded2)) {
            /* uses up potion, doesn't set obj->greased */
            if (!Blind)
                pline("%s %s with an oily sheen.", Yname2(obj),
                      otense(obj, "gleam"));
            else /*if (!uarmg)*/
                pline("%s %s oily.", Yname2(obj), otense(obj, "feel"));
        } else {
            pline("%s %s less %s.", Yname2(obj),
                  otense(obj, !Blind ? "are" : "feel"),
                  (obj->oeroded && obj->oeroded2)
                      ? "corroded and rusty"
                      : obj->oeroded ? "rusty" : "corroded");
            if (obj->oeroded > 0)
                obj->oeroded--;
            if (obj->oeroded2 > 0)
                obj->oeroded2--;
            wisx = TRUE;
        }
        exercise(A_WIS, wisx);
        if (potion->dknown)
            makeknown(potion->otyp);
        debottle_potion(potion);
        return ECMD_TIME;
    }
 more_dips:

    /* Allow filling of MAGIC_LAMPs to prevent identification by player */
    if ((obj->otyp == OIL_LAMP || obj->otyp == MAGIC_LAMP)
        && (potion->otyp == POT_OIL)) {
        /* Turn off engine before fueling, turn off fuel too :-)  */
        if (obj->lamplit || potion->lamplit) {
            useup(potion);
            explode(u.ux, u.uy, 11, d(6, 6), 0, EXPL_FIERY);
            exercise(A_WIS, FALSE);
            return ECMD_TIME;
        }
        /* Adding oil to an empty magic lamp renders it into an oil lamp */
        if ((obj->otyp == MAGIC_LAMP) && obj->spe == 0) {
            obj->otyp = OIL_LAMP;
            obj->age = 0;
        }
        if (obj->age > 1000L) {
            pline("%s %s full.", Yname2(obj), otense(obj, "are"));
            potion->in_use = FALSE; /* didn't go poof */
        } else {
            You("fill %s with oil.", yname(obj));
            check_unpaid(potion);        /* Yendorian Fuel Tax */
            /* burns more efficiently in a lamp than in a bottle;
               diluted potion provides less benefit but we don't attempt
               to track that the lamp now also has some non-oil in it */
            obj->age += (!potion->odiluted ? 4L : 3L) * potion->age / 2L;
            if (obj->age > 1500L)
                obj->age = 1500L;
            debottle_potion(potion);
            exercise(A_WIS, TRUE);
        }
        if (potion->dknown)
            makeknown(POT_OIL);
        obj->spe = 1;
        update_inventory();
        return ECMD_TIME;
    }

    potion->in_use = FALSE; /* didn't go poof */
    if ((obj->otyp == UNICORN_HORN || obj->oclass == GEM_CLASS)
        && (mixture = mixtype(obj, potion)) != STRANGE_OBJECT) {
        char oldbuf[BUFSZ], newbuf[BUFSZ];
        short old_otyp = potion->otyp;
        boolean old_dknown = FALSE;
        boolean more_than_one = potion->quan > 1L;

        oldbuf[0] = '\0';
        if (potion->dknown) {
            old_dknown = TRUE;
            Sprintf(oldbuf, "%s ", hcolor(OBJ_DESCR(objects[potion->otyp])));
        }
        /* with multiple merged potions, split off one and
           just clear it */
        if (potion->quan > 1L) {
            singlepotion = splitobj(potion, 1L);
        } else
            singlepotion = potion;

        /* MRKR: Gems dissolve in acid to produce new potions */
		if (obj->oclass == GEM_CLASS && potion->otyp == POT_ACID) {
		    struct obj *singlegem = (obj->quan > 1L ? 
					     splitobj(obj, 1L) : obj);
		    singlegem->in_use = TRUE;
		    if (potion->otyp == POT_ACID && 
                (obj->otyp == POT_WATER
                  || potion->cursed || !rn2(10))) {
                    if (Hallucination && obj->otyp == DILITHIUM_CRYSTAL) {
                        /* Thanks to Robin Johnson */
                        pline("Warning, Captain!  The warp core has been breached!");
                    }
                    dip_potion_explosion(potion, rnd(10));
                    useup(singlegem);
                    return 1;	  
		        }
		    pline("%s dissolves in %s.", The(xname(singlegem)), 
			        the(xname(singlepotion)));
		    makeknown(POT_ACID);
		    useup(singlegem);
		}

        costly_alteration(singlepotion, COST_NUTRLZ);
        singlepotion->otyp = mixture;
        singlepotion->blessed = 0;
        if (mixture == POT_WATER)
            singlepotion->cursed = singlepotion->odiluted = 0;
        else
            singlepotion->cursed = obj->cursed; /* odiluted left as-is */
        singlepotion->bknown = FALSE;
        singlepotion->dknown = FALSE; /* provisionally */
        if (!Blind) {
            if (!Hallucination)
                observe_object(singlepotion);
            *newbuf = '\0';
            if (mixture == POT_WATER && singlepotion->dknown)
                Sprintf(newbuf, "clears");
            else if (!Blind)
                Sprintf(newbuf, "turns %s",
                        hcolor(OBJ_DESCR(objects[mixture])));
            if (*newbuf)
                pline_The("%stonic%s %s.", oldbuf,
                          more_than_one ? " that you dipped into" : "",
                          newbuf);
            else
                pline("Something happens.");

            if (old_dknown
                && !objects[old_otyp].oc_name_known
                && !objects[old_otyp].oc_uname) {
                struct obj fakeobj;

                fakeobj = cg.zeroobj;
                fakeobj.dknown = 1; /* no need to observe_object */
                fakeobj.otyp = old_otyp;
                fakeobj.oclass = POTION_CLASS;
                docall(&fakeobj);
            }
        }
        /* remove potion from inventory and re-insert it, possibly stacking
           with compatible ones; override 'pickup_burden' while doing so */
        hold_potion(singlepotion, "You juggle and drop %s!",
                    doname(singlepotion), (const char *) 0);
        return ECMD_TIME;
    }

    pline("Interesting...");
    return ECMD_TIME;
}

/* *monp grants a wish and then leaves the game */
void
mongrantswish(struct monst **monp)
{
    struct monst *mon = *monp;
    int mx = mon->mx, my = mon->my, glyph = glyph_at(mx, my);

    /* remove the monster first in case wish proves to be fatal
       (blasted by artifact), to keep it out of resulting bones file */
    mongone(mon);
    *monp = 0; /* inform caller that monster is gone */
    /* hide that removal from player--map is visible during wish prompt */
    tmp_at(DISP_ALWAYS, glyph);
    tmp_at(mx, my);
    /* grant the wish */
    makewish();
    /* clean up */
    tmp_at(DISP_END, 0);
}

void
djinni_from_bottle(struct obj *obj)
{
    struct monst *mtmp;
    int chance;

    if (!(mtmp = makemon(&mons[PM_DJINNI], u.ux, u.uy, MM_NOMSG))) {
        pline("It turns out to be empty.");
        return;
    }

    if (!Blind) {
        pline("In a cloud of smoke, %s emerges!", a_monnam(mtmp));
        pline("%s speaks.", Monnam(mtmp));
    } else {
        You("smell acrid fumes.");
        pline("%s speaks.", Something);
    }

    chance = rn2(5);
    if (obj->blessed)
        chance = (chance == 4) ? rnd(4) : 0;
    else if (obj->cursed)
        chance = (chance == 0) ? rn2(4) : 4;
    /* 0,1,2,3,4:  b=80%,5,5,5,5; nc=20%,20,20,20,20; c=5%,5,5,5,80 */

    SetVoice(mtmp, 0, 80, 0);
    switch (chance) {
    case 0:
        verbalize("I am in your debt.  I will grant one wish!");
        /* give a wish and discard the monster (mtmp set to null) */
        mongrantswish(&mtmp);
        break;
    case 1:
        verbalize("Thank you for freeing me!");
        (void) tamedog(mtmp, (struct obj *) 0, FALSE);
        break;
    case 2:
        verbalize("You freed me!");
        mtmp->mpeaceful = TRUE;
        set_malign(mtmp);
        break;
    case 3:
        verbalize("It is about time!");
        if (canspotmon(mtmp))
            pline("%s vanishes.", Monnam(mtmp));
        mongone(mtmp);
        break;
    default:
        verbalize("You disturbed %s, fool!", night() ? "my sleep" : "me");
        mtmp->mpeaceful = FALSE;
        set_malign(mtmp);
        break;
    }
}

/* clone a gremlin or mold (2nd arg non-null implies heat as the trigger);
   hit points are cut in half (odd HP stays with original) */
struct monst *
split_mon(
    struct monst *mon,  /* monster being split */
    struct monst *mtmp) /* optional attacker whose heat triggered it */
{
    struct monst *mtmp2;
    char reason[BUFSZ];

    reason[0] = '\0';
    if (mtmp)
        Sprintf(reason, " from %s heat",
                (mtmp == &gy.youmonst) ? the_your[1]
                                    : (const char *) s_suffix(mon_nam(mtmp)));

    if (mon == &gy.youmonst) {
        if (u.mh > u.mhmax) /* sanity precaution */
            u.mh = u.mhmax;
        mtmp2 = (u.mh > 1) ? cloneu() : (struct monst *) 0;
        if (mtmp2) {
            /* mtmp2 has been created with mhpmax = u.mhmax, mhp = u.mh / 2,
               and u.mh -= mtmp2->mhp; these reductions for both max hp
               can't make either of them exceed corresponding current hp */
            mtmp2->mhpmax = u.mhmax / 2;
            u.mhmax -= mtmp2->mhpmax;
            disp.botl = TRUE;
            You("multiply%s!", reason);
        }
    } else {
        if (mon->mhp > mon->mhpmax) /* sanity precaution */
            mon->mhp = mon->mhpmax;
        mtmp2 = (mon->mhp > 1) ? clone_mon(mon, 0, 0) : (struct monst *) 0;
        if (mtmp2) {
            assert(mon->mhpmax >= mon->mhp); /* mon->mhpmax > 1 */
            /* mtmp2 has been created with mhpmax = mon->mhpmax,
               mhp = mon->mhp / 2, and mon->mh -= mtmp2->mhp;
               dividing max by 2 can't result in it exceeding current */
            mtmp2->mhpmax = mon->mhpmax / 2;
            mon->mhpmax -= mtmp2->mhpmax;
            if (canspotmon(mon))
                pline("%s multiplies%s!", Monnam(mon), reason);
        }
    }
    return mtmp2;
}

/* Character becomes very fast temporarily. */
void
speed_up(long duration)
{
   if (!Very_fast)
       You("are suddenly moving %sfaster.", Fast ? "" : "much ");
   else
       Your("%s get new energy.", makeplural(body_part(LEG)));

   exercise(A_DEX, TRUE);
   incr_itimeout(&HFast, duration);
}

/* dye an object a color, and track the dyed conduct. */
void
dye_obj(struct obj *obj, int color, boolean your_fault) {
    if (!has_odye(obj))
        newodye(obj);
    ODYE(obj) = color;
    if (your_fault)
        u.uconduct.dyer++;
}

/* convert an object's dye index to a string */
const char *
dye_to_name(struct obj *obj) {
    if (!has_odye(obj))
        return "blurple";
    return clr2colorname(ODYE(obj));
}

/* gem alchemy patch */
staticfn short
mix_gem(struct obj *o1)
{
    const char *potion_descr;
    /* Note: you can't create smoky, milky or clear potions */
    switch (o1->otyp) {
        /* white */
    case DILITHIUM_CRYSTAL:
    case SALT_CRYSTAL:
        /* explodes - special treatment in dodip */
        /* here we just want to return something non-zero */
        return POT_WATER;
        break;
    case DIAMOND:
        /* won't dissolve */
        potion_descr = NULL;
        break;
    case OPAL:
        potion_descr = "cloudy";
        break;
        /* red */
    case RUBY:
        potion_descr = "ruby";
        break;
    case GARNET:
        potion_descr = "pink";
        break;
    case JASPER:
        potion_descr = "purple-red";
        break;
        /* orange */
    case JACINTH:
        potion_descr = "orange";
        break;
    case AGATE:
        potion_descr = "swirly";
        break;
        /* yellow */
    case CITRINE:
        potion_descr = "yellow";
        break;
    case CHRYSOBERYL:
        potion_descr = "golden";
        break;
        /* yellowish brown */
    case AMBER:
        potion_descr = "brown";
        break;
    case TOPAZ:
        potion_descr = "murky";
        break;
        /* green */
    case EMERALD:
        potion_descr = "emerald";
        break;
    case TURQUOISE:
        potion_descr = "sky blue";
        break;
    case AQUAMARINE:
        potion_descr = "cyan";
        break;
    case JADE:
        potion_descr = "dark green";
        break;
        /* blue */
    case SAPPHIRE:
        potion_descr = "brilliant blue";
        break;
        /* violet */
    case AMETHYST:
        potion_descr = "magenta";
        break;
    case FLUORITE:
        potion_descr = "white";
        break;
        /* black */
    case BLACK_OPAL:
    case HUNK_OF_CHARCOAL:
        potion_descr = "black";
        break;
    case JET:
        potion_descr = "dark";
        break;
    case OBSIDIAN:
        potion_descr = "effervescent";
        break;
    default:
        potion_descr = NULL;
    }
    if (potion_descr) {
        int typ;
        /* find a potion that matches the description */
        for (typ = POT_GAIN_ABILITY;
            objects[typ].oc_class == POTION_CLASS;
            typ++) {
            if (strcmp(potion_descr, OBJ_DESCR(objects[typ])) == 0) {
                return typ;
            }
        }
    }
    return STRANGE_OBJECT;
}

/* Return percent which a player is resistant -- 100% if from external/race/etc. */
int
how_resistant(int which)
{
    return how_resistant_core(which, TRUE);
}

int
how_resistant_core(int which, boolean id)
{
    int ret = 0;
    int race_adjust = 0;
    /* Now calculate the bonuses from the player's gear */
    if (uarm) {
        ret += partial_armor_resistance(which, uarm, id);
    }
    if (uarmc) {
        ret += partial_armor_resistance(which, uarmc, id);
    }
    if (uarmh) {
        ret += partial_armor_resistance(which, uarmh, id);
    }
    if (uarmf) {
        ret += partial_armor_resistance(which, uarmf, id);
    }
    if (uarms) {
        ret += partial_armor_resistance(which, uarms, id);
    }
    if (uarmg) {
        ret += partial_armor_resistance(which, uarmg, id);
    }
    if (uarmu) {
        ret += partial_armor_resistance(which, uarmu, id);
    }

    /* Race bonuses */ 
    if (!Upolyd) {
        race_adjust += gu.urace.race_res[which - 1];
        if (Race_if(PM_ANACRUSIS)) {
            if (u.uroleplay.anacrusis_rt)
                race_adjust -= ((timet_delta(getnow(), urealtime.start_timing))
                                    / ANC_VOICE_INCREMENT);
            else
                race_adjust -= (svm.moves / ANC_VOICE_INCREMENT);
        }
        ret += race_adjust;
    }

    #if 0
    /* Being wet changes your resistances */
    if (Dripping) {
        switch (which) {
            case FIRE_RES:
                ret += 50;
                break;
            case COLD_RES:
                ret -= 50;
                break;
            case SHOCK_RES:
                ret -= 50;
                break;
            default:
                break;
        }
    }
    #endif

    /* externals and level/race based intrinsics always provide 100%
	 * as do monster resistances */
    if (id) {
        if (u.uprops[which].extrinsic ||
            u.uprops[which].intrinsic ||
                (gy.youmonst.mintrinsics & (1 << (which-1)))) { /* depends on FIRE_RES/MR_FIRE order matching! */
            ret += 100;
            ret = max(100, ret);
        }
    }

	return ret;
}

/* Handles the damage-reduction shuffle necessary to convert 80% resistance
 * into 20% damage (and keeps the floating-point silliness out of the main lines */
int
resist_reduce(int amount, int which)
{
	float tmp = 100 - how_resistant(which);
	tmp /= 100;
    if (tmp <= 0 && tmp > -1.0) {
        tmp = 0;
    } else if (tmp <= -1.0) {
        tmp = -1.0;
    }
	debugpline2("incoming: %d  outgoing: %d", amount, (int) ((float) amount * tmp));
	return (int) ((float) amount * tmp);
}

/* armor modifies resistance slightly */
int
partial_armor_resistance(int res, struct obj *obj, boolean id)
{
    int ret = 0;
    if (objects[obj->otyp].oc_material != obj->material)
        ret += MAT_RES(obj->material, res);
    if ((obj->o_id % 7) == (unsigned int) res)
        ret += 5;
    if (id || obj->bknown) {
        if (obj->blessed)
            ret += 1;
        if (obj->cursed)
            ret -= 1;
    }
    if (obj->oprop && (id || obj->pknown)) {
        if (has_oprop(obj, OPROP_BOREAL)) {
            if (res == COLD_RES)
                ret += 30;
            else if (res == FIRE_RES)
                ret -= 20;
        }
        if (has_oprop(obj, OPROP_BLAZING)) {
            if (res == FIRE_RES)
                ret += 30;
            else if (res == COLD_RES)
                ret -= 20;
        }
        if (has_oprop(obj, OPROP_CRACKLING) && res == SHOCK_RES)
            ret += 30;
        if (has_oprop(obj, OPROP_SUBTLE) && res == POISON_RES)
            ret += 30;
        if (has_oprop(obj, OPROP_ANTIMAGIC))
            ret -= 5;
    }
    ret += OBJ_RESIST(objects[obj->otyp], res);
    return ret;
}

/*potion.c*/
