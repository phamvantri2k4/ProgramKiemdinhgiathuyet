#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 1000
#define PI 3.141592653589793

int doc_csv(const char *tenfile, double data[]) {
    FILE *f = fopen(tenfile, "r");
    if (!f) return -1; 
    int n = 0;
    while (fscanf(f, "%lf", &data[n]) == 1) {
        n++;
        if (fgetc(f) == '\n') continue;
    }
    fclose(f);
    return n;
}

int nhap_file(const char *thongbao, double data[]) {
    char tenfile[100];
    int n;
    do {
        printf("%s", thongbao);
        scanf("%s", tenfile);
        n = doc_csv(tenfile, data);
        if (n == -1) printf("Khong mo duoc file %s. Vui long nhap lai!\n", tenfile);
    } while (n == -1);
    return n;
}

double trung_binh(double a[], int n) {
    double tong = 0;
    for (int i = 0; i < n; i++) tong += a[i];
    return tong / n;
}

double phuong_sai(double a[], int n) {
    double mean = trung_binh(a, n);
    double sum = 0;
    for (int i = 0; i < n; i++) sum += (a[i] - mean) * (a[i] - mean);
    return sum / (n - 1);
}

double cdf_norm(double x) {
    return 0.5 * (1.0 + erf(x / sqrt(2.0)));
}

double p_value_z(double z) {
    return 2.0 * (1.0 - cdf_norm(fabs(z)));
}

double pdf_t(double t, int df) {
    double num = tgamma((df + 1.0) / 2.0);
    double den = sqrt(df * PI) * tgamma(df / 2.0);
    return (num / den) * pow(1.0 + (t * t) / df, -(df + 1.0) / 2.0);
}

double cdf_t(double t, int df) {
    t = fabs(t);
    int N = 10000;
    double a = 0.0, b = t;
    double h = (b - a) / N;
    double sum = pdf_t(a, df) + pdf_t(b, df);
    for (int i = 1; i < N; i++) {
        double x = a + i * h;
        sum += pdf_t(x, df) * (i % 2 == 0 ? 2 : 4);
    }
    double integral = sum * h / 3.0;
    return 0.5 + integral;
}

double p_value_t(double t, int df) {
    return 2.0 * (1.0 - cdf_t(fabs(t), df));
}

double pdf_chi2(double x, int k) {
    if (x <= 0) return 0;
    return pow(x, k/2.0 - 1) * exp(-x/2.0) / (pow(2, k/2.0) * tgamma(k/2.0));
}

double cdf_chi2(double x, int k) {
    int N = 10000;
    double a = 0, b = x;
    double h = (b - a) / N;
    double sum = pdf_chi2(a, k) + pdf_chi2(b, k);
    for (int i = 1; i < N; i++) {
        double val = a + i*h;
        sum += pdf_chi2(val, k) * (i % 2 == 0 ? 2 : 4);
    }
    return sum * h / 3.0;
}

double p_value_chi2(double chi2, int k) {
    double cdf = cdf_chi2(chi2, k);
    double left = cdf;              
    double right = 1.0 - cdf;       
    return 2.0 * fmin(left, right); 
}


double pdf_f(double x, int d1, int d2) {
    if (x <= 0) return 0;
    double num = sqrt(pow(d1*x, d1) * pow(d2, d2) / pow(d1*x + d2, d1 + d2));
    num *= tgamma((d1+d2)/2.0);
    double den = tgamma(d1/2.0) * tgamma(d2/2.0) * x;
    return num / den;
}

double cdf_f(double x, int d1, int d2) {
    int N = 10000;
    double a = 0, b = x;
    double h = (b - a) / N;
    double sum = pdf_f(a, d1, d2) + pdf_f(b, d1, d2);
    for (int i = 1; i < N; i++) {
        double val = a + i*h;
        sum += pdf_f(val, d1, d2) * (i % 2 == 0 ? 2 : 4);
    }
    return sum * h / 3.0;
}

double p_value_f(double F, int d1, int d2) {
    return 2.0 * fmin(1.0 - cdf_f(F, d1, d2), cdf_f(F, d1, d2));
}

int main() {
    double data[MAX], data2[MAX];
    int chon, n, n2;
    double mu0, sigma, alpha;

    while (1) {
        printf("\n=== CHUONG TRINH KIEM DINH GIA THUYET ===\n");
        printf("1. Z-test (biet sigma)\n");
        printf("2. t-test (1 mau)\n");
        printf("3. Chi-square test (kiem dinh phuong sai)\n");
        printf("4. F-test (so sanh 2 phuong sai)\n");
        printf("0. Thoat\n");
        printf("Chon: ");
        if (scanf("%d", &chon) != 1) return 0;
        if (chon == 0) break;

        if (chon == 4) {
            n = nhap_file("Nhap file CSV mau 1: ", data);
            n2 = nhap_file("Nhap file CSV mau 2: ", data2);
        } else {
            n = nhap_file("Nhap file CSV: ", data);
        }

        printf("Nhap alpha : ");
        scanf("%lf", &alpha);

        if (chon == 1) { 
            printf("Nhap mu0: ");
            scanf("%lf", &mu0);
            printf("Nhap sigma: ");
            scanf("%lf", &sigma);

            double mean = trung_binh(data, n);
            double z = (mean - mu0) / (sigma / sqrt(n));
            double p = p_value_z(z);

            printf("\n=== KET QUA Z-TEST ===\n");
            printf("%-20s %-20s %-20s %-20s\n", "Z", "Trung binh", "Sigma", "Ket luan");
            printf("%-20.4f %-20.4f %-20.4f %-20s\n", z, mean, sigma, (p <= alpha) ? "Bac bo H0" : "Chap nhan H0");
        }
        else if (chon == 2) {
            printf("Nhap mu0: ");
            scanf("%lf", &mu0);

            double mean = trung_binh(data, n);
            double s = sqrt(phuong_sai(data, n));
            double t = (mean - mu0) / (s / sqrt(n));
            double p = p_value_t(t, n-1);

            printf("\n=== KET QUA T-TEST ===\n");
            printf("%-20s %-20s %-20s %-20s\n", "t", "Trung binh", "S", "Ket luan");
            printf("%-20.4f %-20.4f %-20.4f %-20s\n", t, mean, s, (p <= alpha) ? "Bac bo H0" : "Chap nhan H0");
        }
        else if (chon == 3) {
            printf("Nhap sigma0^2: ");
            scanf("%lf", &sigma);

            double s2 = phuong_sai(data, n);
            double chi2 = (n - 1) * s2 / sigma;
            double p = p_value_chi2(chi2, n-1);

            printf("\n=== KET QUA CHI-SQUARE TEST ===\n");
            printf("%-20s %-20s %-20s %-20s\n", "Chi2", "s^2", "Sigma0^2", "Ket luan");
            printf("%-20.4f %-20.4f %-20.4f %-20s\n",
                chi2, s2, sigma, (p <= alpha) ? "Bac bo H0" : "Chap nhan H0");
        }

        else if (chon == 4) { 
            double s1 = phuong_sai(data, n);
            double s2 = phuong_sai(data2, n2);
            double F = s1 / s2;
            double p = p_value_f(F, n-1, n2-1);

            printf("\n=== KET QUA F-TEST ===\n");
            printf("%-20s %-20s %-20s %-20s\n", "Gia tri F", "s1^2", "s2^2", "Ket luan");
            printf("%-20.4f %-20.4f %-20.4f %-20s\n", F, s1, s2, (p <= alpha) ? "Bac bo H0" : "Chap nhan H0");
        }
    }
    return 0;
}
