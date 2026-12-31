# frozen_string_literal: true

RSpec.describe GoGem::Util do
  describe ".ruby_minor_version_build_tag" do
    subject { GoGem::Util.ruby_minor_version_build_tag(ruby_version) }

    let(:ruby_version) { "3.4.1" }

    it { should eq "ruby_3_4" }
  end

  describe ".musl?" do
    subject { GoGem::Util.musl?(platform) }

    context "with musl" do
      let(:platform) { "x86_64-linux-musl" }

      it { should eq true }
    end

    context "with glibc" do
      let(:platform) { "x86_64-linux" }

      it { should eq false }
    end
  end
end
