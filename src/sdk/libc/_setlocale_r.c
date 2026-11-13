#include "locale.h"
#include "string.h"
#include "newlib_reent.h"

int __mb_cur_max = 1;

static const struct lconv lconv = {
    ".", "", "", "", "", "", "", "", "", "",
    127, 127, 127, 127, 127, 127, 127, 127
};

char* _setlocale_r(struct _reent* ptr, int category, const char* locale)
{
    if (locale) {
        if (!strcmp(locale, "C") || !strcmp(locale, "")) {
            ptr->_current_category = category;
            ptr->_current_locale = locale;
        }
        else {
            return 0;
        }
    }

    return "C";
}

struct lconv* _localeconv_r(struct _reent* ptr)
{
    return (struct lconv*)&lconv;
}

char* setlocale(int category, const char* locale)
{
    return _setlocale_r(_impure_ptr, category, locale);
}

struct lconv* localeconv(void)
{
    return _localeconv_r(_impure_ptr);
}
