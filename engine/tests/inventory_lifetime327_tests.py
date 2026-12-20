"""Replay inventory drawing versus cleanup with MSVC and no game assets.

Run in an x64 MSVC environment with --out <temporary directory>. Pass --source
<engine root> to check an older tree. The draw method keeps its real outer scope,
snapshot and item loop. Only the D3D grid and coordinate calculations are omitted.
"""
import argparse
from pathlib import Path
import subprocess


def method(text, signature):
    start = text.index(signature)
    return text[start:text.index('\n}', start) + 2]


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--source', type=Path, default=Path(__file__).resolve().parents[1])
    parser.add_argument('--compiler', default='cl.exe')
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    ui = args.source / 'src/xrGame/ui'
    grid = (ui / 'UIDragDropListEx.cpp').read_text(encoding='utf-8')
    menus = (ui / 'UIGameCustom.cpp').read_text(encoding='utf-8')
    draw = method(grid, 'void CUICellContainer::Draw()')
    draw = (draw[:draw.index('Frect clientArea;')] + 'int tgt_cells = 0;\n' +
            draw[draw.index('GetCellsInRange(tgt_cells,'):draw.index('// fill cell buffer')] +
            draw[draw.index('//draw shown items'):].replace('UI().PopScissor\t\t\t();', ''))
    methods = '\n'.join([draw, method(grid, 'void CUICellContainer::ClearAll('),
                         method(grid, 'CUICellItem* CUICellContainer::RemoveItem('),
                         method(menus, 'void CUIGameCustom::HideActorMenu()')])
    code = r'''
#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <cstdio>
#include <future>
#include <mutex>
#include <vector>
#include <thread>
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "failed at %d: %s\n",__LINE__,#x); std::exit(2); } } while (0)
#define VERIFY(x) CHECK(x)
#define R_ASSERT(x) CHECK(x)
using u16 = unsigned short;
template<class T> using xr_vector = std::vector<T>;
using xrCriticalSection = std::recursive_mutex;
using xrCriticalSectionGuard = std::lock_guard<xrCriticalSection>;
xrCriticalSection ui_lock;
struct Owner { u16 id; u16 object_id() {return id;} };
using PIItem = Owner*;
struct Ivector2 {
    int x=0,y=0;
    Ivector2& set(int a,int b){x=a;y=b;return *this;}
    Ivector2& add(Ivector2 b){x+=b.x;y+=b.y;return *this;}
};
struct {unsigned dwFrame=1;} Device;
struct CUICellItem;
struct CUIWindow { virtual CUICellItem* ui_cast_cell_item(){return nullptr;} };
using WINDOW_LIST_it=std::vector<CUIWindow*>::iterator;
std::atomic<int> alive{0}, draws{0};
struct CUICellItem : CUIWindow {
    Owner* m_pData;
    bool m_b_destroy_childs=true;
    unsigned m_drawn_frame=0;
    CUICellItem* child=nullptr;
    explicit CUICellItem(Owner& o):m_pData(&o){++alive;}
    ~CUICellItem(){CHECK(!child);--alive;}
    CUICellItem* ui_cast_cell_item() override{return this;}
    bool IsAutoDelete(){return false;}
    void Draw(){CHECK(m_pData && alive>0);m_drawn_frame=Device.dwFrame;++draws;}
    int ChildsCount(){return child!=nullptr;}
    bool HasChild(CUICellItem* c){return c==child;}
    CUICellItem* PopChild(CUICellItem*){auto c=child;child=nullptr;return c;}
    Ivector2 GetGridSize(){return {2,1};}
    void SetOwnerList(void*){}
};
void delete_data(CUICellItem* p){CHECK(!p->m_b_destroy_childs && !p->m_pData);delete p;}
struct CUICell {
    CUICellItem* m_item;
    void Clear(){m_item=nullptr;}
    bool Empty(){return !m_item;}
};
using UI_CELLS_VEC_IT=std::vector<CUICell>::iterator;
struct Parent {bool GetVerticalPlacement(){return false;}} parent;
struct CUICellContainer {
    xrCriticalSection csUi;
    std::vector<CUICell> m_cells,m_cells_to_draw;
    std::vector<CUIWindow*> m_ChildWndList;
    Parent* m_pParentDragDropList=&parent;
    std::promise<void> copied,attempted;
    void Draw();
    void ClearAll(bool,xr_vector<u16> ignored={});
    CUICellItem* RemoveItem(CUICellItem*,bool);
    void GetCellsInRange(int,std::vector<CUICell>& result){
        result=m_cells;
        copied.set_value();
        attempted.get_future().wait();
    }
    void DetachChild(CUIWindow* w){
        xrCriticalSectionGuard lock(csUi);
        auto it=std::find(m_ChildWndList.begin(),m_ChildWndList.end(),w);
        CHECK(it!=m_ChildWndList.end());
        m_ChildWndList.erase(it);
    }
    Ivector2 GetItemPos(CUICellItem*){return {0,0};}
    CUICell& GetCellAt(Ivector2 p){return m_cells.at(p.x);}
    CUICellItem* add(Owner& o){
        auto item=new CUICellItem(o);
        m_ChildWndList.push_back(item);
        m_cells.push_back({item});m_cells.push_back({item});
        return item;
    }
};
struct Menu {
    bool shown=true;
    bool IsShown(){return shown;}
    void HideDialog(){
        std::thread check([]{CHECK(!::ui_lock.try_lock());});
        check.join();shown=false;
    }
};
struct CUIGameCustom{
    Menu* m_ActorMenu;
    xrCriticalSection ui_lock;
    void HideActorMenu();
};
''' + methods + r'''
int main(){
    Owner a{1},b{2},c{3};
    for(int pass=0; pass<512; ++pass){
        CUICellContainer list;
        auto root=list.add(a);
        root->child=new CUICellItem(b);
        auto last=list.add(c);
        draws=0;
        std::thread worker([&]{
            list.copied.get_future().wait();
            // The old engine fails here before touching any dangling pointer.
            CHECK(!list.csUi.try_lock());
            list.attempted.set_value();
            if(pass%2==0){
                list.ClearAll(true,{3});
            } else {
                CHECK(list.RemoveItem(root,true)==root);
                delete root->PopChild(nullptr);
                delete root;
            }
        });
        list.Draw();
        worker.join();
        CHECK(draws==2 && alive==1 && list.m_ChildWndList.size()==1);
        CHECK(list.m_ChildWndList.front()==last && list.m_cells[2].m_item==last);
        CHECK(list.m_cells[0].Empty() && list.m_cells[1].Empty());
        list.ClearAll(true);
        CHECK(!alive && list.m_ChildWndList.empty());
    }
    CUICellContainer list;
    auto first=list.add(a);
    auto second=list.add(b);
    auto third=list.add(c);
    list.ClearAll(false,{2});
    CHECK(alive==3 && list.m_ChildWndList.size()==1 && list.m_ChildWndList[0]==second);
    delete first;delete third;
    list.ClearAll(true);list.ClearAll(true);
    CHECK(!alive);
    Menu menu;
    CUIGameCustom hud{&menu};
    hud.HideActorMenu();hud.HideActorMenu();
    CHECK(!menu.shown);
    puts("PASS 512 draw interleavings, stacks, retained cells, detach, HUD exclusion");
}
'''
    (args.out / 'replay.cpp').write_text(code, encoding='utf-8')
    subprocess.run([args.compiler, '/nologo', '/EHsc', '/std:c++17', '/utf-8', '/O2',
                    'replay.cpp', '/Fe:replay.exe'], cwd=args.out, check=True)
    subprocess.run([str(args.out.resolve() / 'replay.exe')], cwd=args.out, timeout=30, check=True)


if __name__ == '__main__':
    main()
