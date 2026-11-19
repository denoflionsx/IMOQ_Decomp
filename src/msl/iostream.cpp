#line 2 "C:\\CodeWarrior\\2.4_FE_Based_4.2.5\\PS2 Support\\Msl\\MSL_C++\\MSL_Common\\Src\\iostream.cpp"
#include "msl/iostream"
#include "msl/fstream"
#include "msl/memory"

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
istream cin;
ostream cout;
ostream clog;
ostream cerr;
wistream wcin;
wostream wcout;
wostream wclog;
wostream wcerr;
#pragma suppress_init_code off

__nInit::__nInit()
{
    static filebuf fin(_impure_ptr->_stdin);
    static filebuf fout(_impure_ptr->_stdout);
    static filebuf ferr(_impure_ptr->_stderr);
    if (ninit_cnt_s++ == 0) {
        new (&cin) istream(&fin);
        new (&cout) ostream(&fout);
        new (&cerr) ostream(&ferr);
        new (&clog) ostream(&ferr);
        cin.tie(&cout);
        cerr.tie(&cout);
        cerr.setf(ios_base::unitbuf);
        clog.tie(&cout);
        fin.pubsetbuf(0, 0);
        fout.pubsetbuf(0, 0);
        ferr.pubsetbuf(0, 0);
    }
}

__nInit::~__nInit()
{
    if (--ninit_cnt_s == 0) {
        cout.flush();
        cerr.flush();
        clog.flush();
        __destroy(&cin);
        __destroy(&cout);
        __destroy(&cerr);
        __destroy(&clog);
    }
}

__wInit::__wInit()
{
    static wfilebuf wfin(_impure_ptr->_stdin);
    static wfilebuf wfout(_impure_ptr->_stdout);
    static wfilebuf wferr(_impure_ptr->_stderr);
    if (winit_cnt_s++ == 0) {
        new (&wcin) wistream(&wfin);
        new (&wcout) wostream(&wfout);
        new (&wcerr) wostream(&wferr);
        new (&wclog) wostream(&wferr);
        wcin.tie(&wcout);
        wcerr.tie(&wcout);
        wcerr.setf(ios_base::unitbuf);
        wclog.tie(&wcout);
        wfin.pubsetbuf(0, 0);
        wfout.pubsetbuf(0, 0);
        wferr.pubsetbuf(0, 0);
    }
}

__wInit::~__wInit()
{
    if (--winit_cnt_s == 0) {
        wcout.flush();
        wcerr.flush();
        wclog.flush();
        __destroy(&wcin);
        __destroy(&wcout);
        __destroy(&wcerr);
        __destroy(&wclog);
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



// The empty id() leaves __sinit only this member's guard
template <class charT> locale::id ctype<charT>::id;





}
