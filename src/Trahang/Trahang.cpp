#include "Trahang.h"
#include "../Tienich/Tienich.h"
#include <fstream>
#include <filesystem>

long long PhieuTra::tong_hoan() const {
    long long t = 0;
    for (int i = 0; i < dong.size(); i++) t += dong[i].thanh_tien();
    return t;
}

int PhieuTra::tong_so_luong() const {
    int t = 0;
    for (int i = 0; i < dong.size(); i++) t += dong[i].sl;
    return t;
}

// | thoi_gian_tra | ma_hd | ma_kh | ma_nv_xu_ly | thoi_gian_mua | idsp | ten | color | size | sl | don_gia | giam_gia | ly_do |
static const int SO_COT = 13;
static const int RONG_COT[SO_COT] = { RONG_DT_THOI_GIAN, RONG_DT_MA_HD, RONG_DT_MA_KH, RONG_DT_MA_NV, RONG_DT_THOI_GIAN,
                                      RONG_DT_IDSP, RONG_DT_TEN, RONG_DT_MAU, RONG_DT_SIZE, RONG_DT_SL,
                                      RONG_DT_DON_GIA, RONG_DT_GIAM_GIA, RONG_LY_DO };

static string tieu_de() {
    const string cot[SO_COT] = { "Time trả", "idHĐ", "maKH", "maNV xử lý", "Time mua", "idsp", "name", "Color", "Size",
                                 "Số lượng", "Đơn giá", "giảm giá", "Lý do" };
    return dong_bang(cot, RONG_COT, SO_COT);
}

static string dong_phieu(const PhieuTra &p, const GiaoDich &g) {
    const string cot[SO_COT] = { to_string(p.thoi_gian_tra), p.ma_hd, p.ma_kh, p.ma_nv, to_string(g.thoi_gian),
                                 g.idsp, g.ten, g.color, g.size, to_string(g.sl),
                                 to_string(g.don_gia), to_string(g.giam_gia), p.ly_do };
    return dong_bang(cot, RONG_COT, SO_COT) + "\n";
}

bool NhatKyTraHang::doc_file(const string &duong_dan) {
    file = duong_dan;
    ds.clear();
    ifstream fin(file);
    if (!fin.is_open()) return true;           // chưa ai trả hàng: không phải lỗi
    string line;
    while (getline(fin, line)) {
        if (cat_khoang_trang(line).empty()) continue;
        string tok[SO_COT];
        int n = tach_dong_bang(line, tok, SO_COT);
        bool la_so = !tok[0].empty() && tok[0].find_first_not_of("0123456789") == string::npos;
        if (!la_so || n < 12) continue;        // dòng tiêu đề / dòng hỏng thì bỏ qua
        try {
            GiaoDich g;
            long long tg_tra = stoll(tok[0]);
            g.ma_hd = tok[1]; g.ma_kh = tok[2];
            g.thoi_gian = stoll(tok[4]);
            g.idsp = tok[5]; g.ten = tok[6]; g.color = tok[7]; g.size = tok[8];
            g.sl = stoi(tok[9]); g.don_gia = stoll(tok[10]); g.giam_gia = stoll(tok[11]);
            // dòng liền nhau cùng (hóa đơn, lúc trả) thuộc cùng 1 phiếu
            if (ds.empty() || ds[ds.size() - 1].ma_hd != tok[1] || ds[ds.size() - 1].thoi_gian_tra != tg_tra) {
                PhieuTra p;
                p.ma_hd = tok[1]; p.ma_kh = tok[2]; p.ma_nv = tok[3]; p.thoi_gian_tra = tg_tra;
                if (n > 12) p.ly_do = tok[12];
                ds.push_back(p);
            }
            g.ma_nv = "";                      // người BÁN không lưu trong nhật ký (cột ma_nv ở đây là người xử lý trả)
            ds[ds.size() - 1].dong.push_back(g);
        } catch (...) {}
    }
    return true;
}

bool NhatKyTraHang::them(const PhieuTra &p) {
    if (p.dong.empty()) return false;
    string noi_dung;
    for (int i = 0; i < p.dong.size(); i++) noi_dung += dong_phieu(p, p.dong[i]);

    bool can_tieu_de = true;
    {
        ifstream f(file);
        can_tieu_de = !f.is_open() || f.peek() == ifstream::traits_type::eof();
    }
    ofstream fout(file, ios::app);
    if (!fout.is_open()) return false;
    if (can_tieu_de) fout << tieu_de() << '\n';
    fout << noi_dung;                          // ghi MỘT lần cả phiếu
    fout.flush();
    if (!fout) return false;
    ds.push_back(p);
    return true;
}

// Bỏ phiếu cuối khỏi RAM và ghi lại cả file (chỉ dùng khi bước sau của trả hàng thất bại)
bool NhatKyTraHang::xoa_phieu_cuoi() {
    if (ds.empty()) return false;
    ds.remove(ds.size() - 1);
    string tam = file + ".tmp";
    {
        ofstream fout(tam);
        if (!fout.is_open()) return false;
        if (ds.size() > 0) {
            fout << tieu_de() << '\n';
            for (int i = 0; i < ds.size(); i++)
                for (int k = 0; k < ds[i].dong.size(); k++) fout << dong_phieu(ds[i], ds[i].dong[k]);
        }
        fout.close();
        if (fout.fail()) return false;
    }
    error_code ec;
    if (ds.size() == 0) { filesystem::remove(file, ec); filesystem::remove(tam, ec); return true; }
    filesystem::rename(tam, file, ec);
    return !ec;
}
