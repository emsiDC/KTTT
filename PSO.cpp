#include <bits/stdc++.h>
using namespace std;


//HÀM TẠO SỐ NGẪU NHIÊN [0,1]
double rand01(mt19937 &rng) {
    uniform_real_distribution<double> dist(0.0, 1.0);
    return dist(rng);
}


//HÀM MỤC TIÊU — Ở ĐÂY DÙNG SPHERE FUNCTION
//f(x) = sum(x_i^2)

double objective(const vector<double> &x) {
    double s = 0.0;
    for (double xi : x) s += xi * xi;
    return s;
}


//  CẤU TRÚC MỘT HẠT (PARTICLE)
//  - vị trí x
//  - vận tốc v
//  - vị trí tốt nhất cá nhân pbest
//  - giá trị pbest_val

struct Particle {
    vector<double> x;        // vị trí hiện tại
    vector<double> v;        // vận tốc hiện tại
    vector<double> pbest;    // vị trí tốt nhất từng đạt được
    double pbest_val;        // giá trị tốt nhất từng đạt được
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);  
    //CÁC THÔNG SỐ BÀI TOÁN
    int dim = 30;                 // số chiều của bài toán
    int swarm_size = 50;          // số lượng hạt trong quần thể
    int max_iter = 200;           // số vòng lặp tối đa
    double xmin = -5.12, xmax = 5.12; // giới hạn tìm kiếm 

    //THAM SỐ PSO THEO CHUẨN GỐC 
    double w = 0.729;            // trọng số quán tính
    double c1 = 1.49445;         // hệ số nhận thức cá nhân
    double c2 = 1.49445;         // hệ số xã hội (toàn bầy)

    //     RANDOM KHỞI TẠO QUẦN THỂ
    mt19937 rng((uint32_t)chrono::high_resolution_clock::now().time_since_epoch().count());

    uniform_real_distribution<double> posdist(xmin, xmax);                 // phân phối vị trí
    uniform_real_distribution<double> veldist(-(xmax - xmin), (xmax - xmin)); // phân phối vận tốc

    // Tạo quần thể swarm
    vector<Particle> swarm(swarm_size);

    // Vị trí tốt nhất toàn cục (gbest)
    vector<double> gbest_pos(dim);
    double gbest_val = numeric_limits<double>::infinity();

    //KHỞI TẠO BAN ĐẦU
    for (int i = 0; i < swarm_size; ++i) {
        swarm[i].x.assign(dim, 0.0);
        swarm[i].v.assign(dim, 0.0);
        swarm[i].pbest.assign(dim, 0.0);

        // khởi tạo vị trí & vận tốc từng chiều
        for (int d = 0; d < dim; ++d) {
            swarm[i].x[d] = posdist(rng);       // vị trí ngẫu nhiên
            swarm[i].v[d] = veldist(rng) * 0.1; // vận tốc nhỏ ban đầu
            swarm[i].pbest[d] = swarm[i].x[d];  // pbest = vị trí đầu
        }

        // tính pbest_val ban đầu
        swarm[i].pbest_val = objective(swarm[i].x);

        // cập nhật gbest nếu tốt hơn
        if (swarm[i].pbest_val < gbest_val) {
            gbest_val = swarm[i].pbest_val;
            gbest_pos = swarm[i].pbest;
        }
    }

    //VÒNG LẶP PSO CHÍNH
    for (int iter = 0; iter < max_iter; ++iter) {

        //duyệt các hạt
        for (int i = 0; i < swarm_size; ++i) {
            Particle &p = swarm[i];

            //cập nhật vận tốc và vị trí
            for (int d = 0; d < dim; ++d) {

                double rp = rand01(rng); // random [0,1]
                double rg = rand01(rng);

              
                //CẬP NHẬT VẬN TỐC — PSO GỐC
                //v = w*v + c1*rp*(pbest-x) + c2*rg*(gbest-x)
                p.v[d] = w * p.v[d]
                         + c1 * rp * (p.pbest[d] - p.x[d])
                         + c2 * rg * (gbest_pos[d] - p.x[d]);

              
                //CẬP NHẬT VỊ TRÍ
                p.x[d] += p.v[d];

                //KIỂM TRA GIỚI HẠN (BOUNDARY)
                if (p.x[d] < xmin) {
                    p.x[d] = xmin;
                    p.v[d] = 0.0;  //reset vận tốc khi đụng biên
                }
                if (p.x[d] > xmax) {
                    p.x[d] = xmax;
                    p.v[d] = 0.0;
                }
            }

            //tính giá trị mới của hạt
            double val = objective(p.x);

            //cập nhật pbest nếu tốt hơn
            if (val < p.pbest_val) {
                p.pbest_val = val;
                p.pbest = p.x;
            }

            //cập nhật gbest nếu tốt hơn
            if (val < gbest_val) {
                gbest_val = val;
                gbest_pos = p.x;
            }
        }

        //In progress mỗi 10 vòng
        if (iter % 10 == 0) {
            cout << "Iter " << iter << "    Best = " << gbest_val << "\n";
        }
    }

   
    //IN KẾT QUẢ CUỐI
    cout << "\nFinal best value: " << gbest_val << "\n";
    cout << "Best position:\n";

    for (int d = 0; d < dim; ++d) {
        cout << gbest_pos[d] << (d + 1 == dim ? "\n" : " ");
    }

    return 0;
}