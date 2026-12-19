#ifndef TRAHANG_H
#define TRAHANG_H
// NHẬT KÝ TRẢ HÀNG
// Khi khách trả hàng, hóa đơn bị GỠ khỏi sổ doanh thu (nên doanh thu, chi tiêu, hạng thành viên quay về như chưa mua)
// và số lượng được cộng lại kho. Để không mất dấu vết, nguyên các dòng hàng bị gỡ được GHI SANG file riêng
// Data/trahang.txt kèm: ai xử lý, lúc nào, lý do. File này KHÔNG tham gia tính doanh thu.
#include <string>
#include "../Cautrucdulieu/Vector.h"
#include "../Doanhthu/Doanhthu.h"
using namespace std;

const char *const FILE_TRA_HANG = "Data/trahang.txt";
const int RONG_LY_DO = 60;          // lý do trả hàng: số ký tự tối đa

// 1 lần trả hàng = nguyên 1 hóa đơn
struct PhieuTra {
    string ma_hd, ma_kh, ma_nv;     // hóa đơn bị trả, khách, NHÂN VIÊN / ADMIN XỬ LÝ việc trả
    long long thoi_gian_tra = 0;    // lúc xử lý trả hàng
    string ly_do;
    VECTOR<GiaoDich> dong;          // các dòng hàng của hóa đơn gốc (giữ nguyên thời gian mua, giá, giảm giá)

    long long tong_hoan() const;    // số tiền hoàn lại cho khách = tổng thành tiền sau giảm giá
    int tong_so_luong() const;
    long long thoi_gian_mua() const { return dong.empty() ? 0 : dong[0].thoi_gian; }
};

class NhatKyTraHang {
private:
    VECTOR<PhieuTra> ds;            // theo thứ tự thời gian (cũ trước)
    string file;
public:
    NhatKyTraHang(const string &duong_dan = FILE_TRA_HANG) : file(duong_dan) {}

    bool doc_file(const string &duong_dan = FILE_TRA_HANG);   // chưa có file thì trống (true)
    bool them(const PhieuTra &p);                             // ghi nối vào file + RAM; lỗi ghi thì RAM không thêm
    bool xoa_phieu_cuoi();                                    // hoàn tác phiếu vừa thêm (khi bước sau thất bại)
    int so_phieu() const { return ds.size(); }
    const PhieuTra &lay(int i) const { return ds[i]; }
};

#endif
