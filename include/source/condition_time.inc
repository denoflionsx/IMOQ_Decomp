#line 2 "include/source/condition_time.inc"
// PAL loads these in order from separate read-only objects.
static const short CURSE_TIME = CONDITION_TIME(90.0f);
#ifdef VERSION_JP
static const short SLEEP_TIME = CONDITION_TIME(10.0f);
#else
static const short SLEEP_TIME = CONDITION_TIME(7.5f);
#endif
static const short CONFUSION_TIME = CONDITION_TIME(5.0f);
static const short CHARM_TIME = CONDITION_TIME(5.0f);
static const short POISON_TIME = CONDITION_TIME(90.0f);
#ifdef VERSION_JP
static const short PARALYSIS_TIME = CONDITION_TIME(10.0f);
static const short SPEED_DOWN_TIME = CONDITION_TIME(30.0f);
#else
static const short PARALYSIS_TIME = CONDITION_TIME(7.5f);
static const short SPEED_DOWN_TIME = CONDITION_TIME(15.0f);
#endif
