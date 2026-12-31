# frozen_string_literal: true

RSpec.describe GoGem::Mkmf do
  describe "#create_go_makefile" do
    gem_name = "new_gem"

    before(:all) do
      @temp_dir = Dir.mktmpdir

      Dir.chdir(@temp_dir) do
        create_go_makefile("#{gem_name}/#{gem_name}", go_build_args: "-gcflags='all=-N -l'")
      end
    end

    after(:all) do
      FileUtils.remove_entry_secure(@temp_dir) if @temp_dir && Dir.exist?(@temp_dir)
    end

    around do |example|
      Dir.chdir(@temp_dir) do
        example.run
      end
    end

    describe file("Makefile") do
      it { should be_file }
      it { should exist }

      # content of create_makefile
      its(:content) { should match(%r{^SHELL = /bin/sh$}) }

      # content of create_go_makefile
      its(:content) { should match(%r{^\$\(DLLIB\): Makefile \$\(srcdir\)/\*\.go$}) }

      context "when using musl", if: GoGem::Util.musl? do
        its(:content) { should match(/GOFLAGS='-tags=ruby_\d+_\d+,musl' CGO_LDFLAGS_ALLOW=/) }
      end

      context "when not using musl", unless: GoGem::Util.musl? do
        its(:content) { should match(/GOFLAGS='-tags=ruby_\d+_\d+' /) }
      end
    end
  end
end
