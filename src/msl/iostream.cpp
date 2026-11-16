// Retail links insert and logic_error's members; the rest is rebuilt from its debug records
#include "msl/iostream"
#include "msl/fstream"

inline void* operator new(unsigned int, void* p)
{
    return p;
}

namespace std {
int ios_base::index_;
int __nInit::ninit_cnt_s;
int __wInit::winit_cnt_s;

// The streams are built in place by __nInit and __wInit
#pragma suppress_init_code on
istream cin(0);
ostream cout(0);
ostream clog(0);
ostream cerr(0);
wistream wcin(0);
wostream wcout(0);
wostream wclog(0);
wostream wcerr(0);
#pragma suppress_init_code off

__nInit::__nInit()
{
    if (ninit_cnt_s++ == 0) {
        static filebuf fin(_impure_ptr->_stdin);
        static filebuf fout(_impure_ptr->_stdout);
        static filebuf ferr(_impure_ptr->_stderr);

        new (&cin) istream(&fin);
        new (&cout) ostream(&fout);
        new (&clog) ostream(&ferr);
        new (&cerr) ostream(&ferr);
    }
}

__nInit::~__nInit()
{
    if (--ninit_cnt_s == 0) {
        cout.flush();
        cerr.flush();
        clog.flush();
    }
}

__wInit::__wInit()
{
    if (winit_cnt_s++ == 0) {
        static wfilebuf wfin(_impure_ptr->_stdin);
        static wfilebuf wfout(_impure_ptr->_stdout);
        static wfilebuf wferr(_impure_ptr->_stderr);

        new (&wcin) wistream(&wfin);
        new (&wcout) wostream(&wfout);
        new (&wclog) wostream(&wferr);
        new (&wcerr) wostream(&wferr);
    }
}

__wInit::~__wInit()
{
    if (--winit_cnt_s == 0) {
        wcout.flush();
        wcerr.flush();
        wclog.flush();
    }
}

ios_base::Init::Init()
{
    static __nInit n;
    static __wInit w;
}

void ios_base::__call_callbacks(event ev)
{
    unsigned int i;

    for (i = cb_siz_; i > 0; i--) {
        cb_vec_[i - 1].first(ev, *this, cb_vec_[i - 1].second);
    }
}

void ios_base::clear(iostate state)
{
    iostate_ = state;
    if (iostate_ & exceptions_) {
        throw failure("ios_base::clear");
    }
}

// The empty id() leaves __sinit only this member's guard
template <class charT> locale::id ctype<charT>::id;

template class ctype<wchar_t>;

// The classic locale's facets
__locale_imp::__locale_imp()
    : name_("C")
{
    ctype<char>* ct = new ctype<char>;

    install(ct, ctype<char>::id);
    install(new ctype<wchar_t>, ctype<wchar_t>::id);
    install(new codecvt<char, char, int>, codecvt<char, char, int>::id);
    install(new codecvt<wchar_t, char, int>, codecvt<wchar_t, char, int>::id);
}

#ifndef __MWERKS__
// Defined by MSL units the retail link dropped; only the modern link needs them
locale::locale()
    : imp_(0)
{
}

locale::~locale()
{
}

unsigned int locale::id::id_count_s;
locale::id ctype<char>::id;
template <class internT, class externT, class stateT> locale::id codecvt<internT, externT, stateT>::id;

ctype<char>::ctype(const mask*, bool, unsigned int)
{
}
#endif
}
