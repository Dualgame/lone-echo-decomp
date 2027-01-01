#include "containers/cmemparms.h"
#include "containers/ctable.h"
#include "essentials/cstream.h"
#include "io/serializers.h"
#include "essentials/cmemorycontext.h"
#include "containers/cflags.h"
#include "numerics/cmath.h"
#include "essentials/cmemory.h"
#include "numerics/c3vector.h"
#include "numerics/cbox.h"
#include "containers/csparsegrid.h"
#include "containers/csparsegrid_internal.h"
#include "containers/csparsegrid_internal2.h"

namespace NRadEngine {

unsigned int CVxCells::Add(CSparseGrid *grid, CVxAddress addr)
{
    ++livec;
    unsigned int id;
    CVxCell *cell;
    if (deadt == (unsigned int)-1) {
        id = (unsigned int)Used();
        Grow((const CVxCell *)0);
        cell = GetEntry(id);
    } else {
        id = deadt;
        cell = GetEntry(id);
        deadt = cell->next;
    }
    unsigned int &bucket = grid->HashBucket(addr);
    cell->addr = addr;
    cell->token = (unsigned int)-1;
    cell->next = bucket;
    cell->prev = (unsigned int)-1;
    if (bucket != (unsigned int)-1)
        GetEntry(bucket)->prev = id;
    bucket = id;
    return id;
}

void CVxCells::Remove(CSparseGrid *grid, unsigned int id)
{
    --livec;
    CVxCell *cell = GetEntry(id);
    CVxCell *next = cell->next != (unsigned int)-1 ? GetEntry(cell->next) : (CVxCell *)0;
    CVxCell *prev = cell->prev != (unsigned int)-1 ? GetEntry(cell->prev) : (CVxCell *)0;
    if (next)
        next->prev = cell->prev;
    if (prev)
        prev->next = cell->next;
    else
        grid->HashBucket(cell->addr) = cell->next;
    cell->token = (unsigned int)-2;
    if (id < Last()) {
        cell->next = deadt;
        deadt = id;
    } else {
        RemoveLast();
    }
}

CSparseGrid::CSparseGrid()
    : tokens(CMemParmsT<unsigned __int64>(0, 512)),
      cells(CMemParmsT<unsigned __int64>(0, 256)),
      records(CMemParmsT<unsigned __int64>(0, 128)),
      chash(),
      coffset(0.0f),
      cside(0.0f),
      cside_(0.0f)
{
    status.clustering = 0;
    status.locked = 0;
    status.wlocked = 0;
    status.hashbits = 16;
}

CSparseGrid::CSparseGrid(float cellside, unsigned int clustering, unsigned __int64 hashbits)
    : tokens(CMemParmsT<unsigned __int64>(0, 512)),
      cells(CMemParmsT<unsigned __int64>(0, 256)),
      records(CMemParmsT<unsigned __int64>(0, 128)),
      chash(),
      coffset(0.0f),
      cside(0.0f),
      cside_(0.0f)
{
    status.clustering = 0;
    status.locked = 0;
    status.wlocked = 0;
    Construct(cellside, clustering, hashbits);
}

CSparseGrid::~CSparseGrid()
{
}

void CSparseGrid::Reset()
{
    tokens.Reset();
    cells.Reset();
    records.Reset();
    chash.Reset();
    coffset = C3Vector(0.0f);
    cside = 0.0f;
    cside_ = 0.0f;
    status.clustering = 0;
    status.locked = 0;
    status.hashbits = 16;
}

void CSparseGrid::Construct(float cellside, unsigned int clustering, unsigned __int64 hashbits)
{
    status.locked = 0;
    Reset();
    cside = cellside;
    cside_ = 1.0f / cellside;
    status.clustering = clustering;
    status.hashbits = CMath::Clamp((unsigned int)hashbits, 4, 16);
    chash.Reset(HashTableEntries(), 0);
    Wipe();
}

void CSparseGrid::Wipe()
{
    tokens.Wipe();
    cells.Wipe();
    records.Wipe();
    CMemory::Fill(chash.GetString(), 0xff, HashTableBytes());
}

void CSparseGrid::Optimize()
{
    tokens.Optimize();
    cells.Optimize();
    records.Optimize();
}

unsigned int CSparseGrid::AddTokenTo(unsigned short record, CVxAddress addr)
{
    CVxRecord &rc = records[record];
    const unsigned int token = tokens.Add();
    CVxToken &tk = tokens[token];
    tk.owner = rc.owner;
    tk.feature = rc.feature;
    tk.next = rc.token;
    rc.token = token;
    unsigned int cell;
    if (!Clustering())
        cell = FindCell(addr);
    else {
        addr.SetC(rc.owner);
        cell = FindCellByCluster(addr);
    }
    if (cell == (unsigned int)-1)
        cell = cells.Add(this, addr);
    CVxCell &cl = cells[cell];
    if (cl.token != (unsigned int)-1)
        tokens[cl.token].previncell = token;
    tk.previncell = cell | 0x80000000;
    tk.nextincell = cl.token;
    cl.token = token;
    return token;
}

void CSparseGrid::DeleteTokensOf(unsigned short record)
{
    while (record != 0xffff) {
        CVxRecord &rc = records[record];
        while (rc.token != (unsigned int)-1) {
            const unsigned __int64 token = rc.token;
            CVxToken &tk = tokens[token];
            rc.token = tk.next;
            if (tk.nextincell != (unsigned int)-1)
                tokens[tk.nextincell].previncell = tk.previncell;
            unsigned int cell = tk.previncell;
            if (!(cell & 0x80000000))
                tokens[cell].nextincell = tk.nextincell;
            else {
                cell &= 0x7fffffff;
                CVxCell &cl = cells[cell];
                cl.token = tk.nextincell;
                if (cl.token == (unsigned int)-1)
                    cells.Remove(this, cell);
            }
            tokens.Remove((unsigned int)token);
        }
        record = rc.next;
    }
}

void CSparseGrid::Voxelize(const CBox &box, unsigned short record)
{
    SVxAddToken temp(record);
    Voxels_(box, temp);
}

#if RAD_SPARSEGRID_ATTACHTOSTREAM
int CVxTokens::AttachToStream(CStream &s)
{
    RAD_CHECK(NRadEngine::AttachToStream(s, *(CTable<CVxToken> *)this, 0));
    RAD_CHECK(s.Read(sizeof(deadt), (char *)&deadt, 1));
    RAD_CHECK(s.Read(sizeof(pad), (char *)&pad, 1));
    return 0;
}

int CVxCells::AttachToStream(CStream &s)
{
    RAD_CHECK(NRadEngine::AttachToStream(s, *(CTable<CVxCell> *)this, 0));
    RAD_CHECK(s.Read(sizeof(deadt), (char *)&deadt, 1));
    RAD_CHECK(s.Read(sizeof(livec), (char *)&livec, 1));
    return 0;
}

int CVxRecords::AttachToStream(CStream &s)
{
    RAD_CHECK(NRadEngine::AttachToStream(s, *(CTable<CVxRecord> *)this, 0));
    RAD_CHECK(s.Read(sizeof(deadt), (char *)&deadt, 1));
    RAD_CHECK(s.Read(sizeof(livec), (char *)&livec, 1));
    RAD_CHECK(s.Read(sizeof(pad), (char *)&pad, 1));
    return 0;
}

int CSparseGrid::AttachToStream(CStream &s)
{
    RAD_CHECK(tokens.AttachToStream(s));
    RAD_CHECK(cells.AttachToStream(s));
    RAD_CHECK(records.AttachToStream(s));
    RAD_CHECK(NRadEngine::AttachToStream(s, chash, 0));
    RAD_CHECK(s.Read(sizeof(coffset), (char *)&coffset, 1));
    RAD_CHECK(s.Read(sizeof(cside), (char *)&cside, 1));
    RAD_CHECK(s.Read(sizeof(cside_), (char *)&cside_, 1));
    RAD_CHECK(s.Read(sizeof(status), (char *)&status, 1));
    return 0;
}

#endif
}
